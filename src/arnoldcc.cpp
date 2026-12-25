#include "ast/function.hpp"
#include "parser.hpp"
#include "lexer.h"
#include "cerror.hpp"

#include <getopt.h>

#include <llvm/Support/TargetSelect.h>

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>

#include <llvm/Analysis/LoopAnalysisManager.h>
#include <llvm/Passes/StandardInstrumentations.h>
#include <llvm/Passes/PassBuilder.h>

#include <llvm/Transforms/InstCombine/InstCombine.h>
#include <llvm/Transforms/Scalar/Reassociate.h>
#include <llvm/Transforms/Scalar/GVN.h>
#include <llvm/Transforms/Scalar/SimplifyCFG.h>
#include <llvm/Transforms/Utils/Mem2Reg.h>

#include <llvm/Support/FileSystem.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/MC/TargetRegistry.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/TargetParser/Host.h>

std::unique_ptr<llvm::LLVMContext> LLVMContext;
std::unique_ptr<llvm::Module> module;
std::unique_ptr<llvm::IRBuilder<>> IRBuilder;
std::unique_ptr<llvm::FunctionPassManager> functionPassManager;
static std::unique_ptr<llvm::LoopAnalysisManager> loopAnalysisManager;
std::unique_ptr<llvm::FunctionAnalysisManager> functionAnalysisManager;
static std::unique_ptr<llvm::CGSCCAnalysisManager> callGraphAnalysisManager;
static std::unique_ptr<llvm::ModuleAnalysisManager> moduleAnalysisManager;
static std::unique_ptr<llvm::PassInstrumentationCallbacks> passInstrumentationCallbacks;
static std::unique_ptr<llvm::StandardInstrumentations> standardInstrumentations;

inline void InitializeModuleAndManagers() {
	LLVMContext = std::make_unique<llvm::LLVMContext>();
	module = std::make_unique<llvm::Module>("ArnoldC", *LLVMContext);

	IRBuilder = std::make_unique<llvm::IRBuilder<>>(*LLVMContext);

	functionPassManager = std::make_unique<llvm::FunctionPassManager>();
	loopAnalysisManager = std::make_unique<llvm::LoopAnalysisManager>();
	functionAnalysisManager = std::make_unique<llvm::FunctionAnalysisManager>();
	callGraphAnalysisManager = std::make_unique<llvm::CGSCCAnalysisManager>();
	moduleAnalysisManager = std::make_unique<llvm::ModuleAnalysisManager>();
	passInstrumentationCallbacks = std::make_unique<llvm::PassInstrumentationCallbacks>();
	standardInstrumentations = std::make_unique<llvm::StandardInstrumentations>(*LLVMContext, true);
	standardInstrumentations->registerCallbacks(*passInstrumentationCallbacks, moduleAnalysisManager.get());

	//TODO: Investigate if there's any further passes worth using
	functionPassManager->addPass(llvm::PromotePass());
	functionPassManager->addPass(llvm::InstCombinePass());
	functionPassManager->addPass(llvm::ReassociatePass());
	functionPassManager->addPass(llvm::GVNPass());
	functionPassManager->addPass(llvm::SimplifyCFGPass());

	llvm::PassBuilder passBuilder;
	passBuilder.registerModuleAnalyses(*moduleAnalysisManager);
	passBuilder.registerFunctionAnalyses(*functionAnalysisManager);
	passBuilder.crossRegisterProxies(*loopAnalysisManager, *functionAnalysisManager, *callGraphAnalysisManager, *moduleAnalysisManager);

	//TODO: Add Module Passes
}

char *base_source_file;

void reportError(const yy::location *location, const char *proto, const char *message) {
	if (location == nullptr) {
		std::fprintf(stderr, "\033[1m%s:%s: \033[1;31merror:\033[1;39m %s\033[0m\n",
						base_source_file, proto, message);
		return;
	}
	std::fprintf(stderr, "\033[1m%s:%s:%u: \033[1;31merror:\033[1;39m %s\033[0m\n",
					location->begin.filename->c_str(), proto, location->begin.line, message);

	if (yyin == nullptr)
		return;
	std::rewind(yyin);
	unsigned line = 1, ch;
	while ((line += std::fgetc(yyin) == '\n') < location->begin.line);
	do {
		ch = std::fgetc(yyin);
	} while (std::fputc((ch != EOF) ? ch : '\n', stderr) != '\n');
}

std::vector<std::unique_ptr<AST::Function>> program;

enum parameter_ids {
	param_target = 1,
	param_mcpu
};

const static struct option parameters[] = {
	{ "output", required_argument, 0, 'o' },
	{ "target",	required_argument, 0, param_target },
	{ "mcpu",	required_argument, 0, param_mcpu },
	{ nullptr,	0,				   0, 0 }
};

static void usage(char *programName) {
	fprintf(stderr, "Usage: %s [--target <triple>] [--mcpu <CPU>] [-o <output.o>] <source.arnoldc>\n", programName);
	exit(2);
}

int main(int argc, char **argv) {
	std::string outputFile = "output.o";
	bool machineCustom = false;
	std::string targetTriple, machineCPU = "generic", machineFeatures; //TODO: Parse features
	{
		extern char *optarg;
		int opt;
		while ((opt = getopt_long(argc, argv, "o:", parameters, nullptr)) != -1) {
			switch (opt) {
				case 'o':
					outputFile = optarg;
					break;

				case param_target:
					targetTriple = optarg;
					break;

				case param_mcpu:
					machineCPU = optarg;
					break;

				default:
					usage(argv[0]);
			}
		}

		extern int optind;
		if (argc <= optind)
			usage(argv[0]);

		base_source_file = argv[optind];
	}

#ifdef CROSS_ARCH
	#define LLVMInitialize_(arch, module) LLVMInitialize ## arch ## module()
	#define LLVMInitialize(arch, module) LLVMInitialize_(arch, module)
	LLVMInitialize(CROSS_ARCH, TargetInfo);
	LLVMInitialize(CROSS_ARCH, Target);
	LLVMInitialize(CROSS_ARCH, TargetMC);
	LLVMInitialize(CROSS_ARCH, AsmPrinter);
	#undef LLVMInitialize_
	#undef LLVMInitialize
#elifdef CROSS_ALL
	llvm::InitializeAllTargets();
	llvm::InitializeAllAsmPrinters();
#else
	llvm::InitializeNativeTarget();
	llvm::InitializeNativeTargetAsmPrinter();
#endif
	InitializeModuleAndManagers();

	if (strcmp(base_source_file, "-")) {
		yyin = fopen(base_source_file, "r");
		if (yyin == NULL) {
			fprintf(stderr, "Could not open %s: %s\n", base_source_file, strerror(errno));
			return errno;
		}
	}

	yy::parser parse(program);
	parse();

	for (auto &function : program) {
		try {
			function->codegen();
		} catch (CompilerError *exception) {
			reportError(exception->where(), function->getName().c_str(), exception->what());
			return 1;
		}
	}

	fclose(yyin);

#ifdef DEBUG
	module->dump();
#endif

	if (targetTriple.empty())
		targetTriple = llvm::sys::getDefaultTargetTriple();

	module->setTargetTriple(targetTriple);

	std::string error;
	const llvm::Target *target = llvm::TargetRegistry::lookupTarget(targetTriple, error);
	if (!target) {
		fprintf(stderr, "Error while looking up target: %s\n", error.c_str());
		return 1;
	}

	llvm::TargetOptions opt;
	llvm::TargetMachine *targetMachine = target->createTargetMachine(targetTriple, machineCPU, machineFeatures, opt, llvm::Reloc::PIC_);

	module->setDataLayout(targetMachine->createDataLayout());

	std::error_code errorCode;
	llvm::raw_fd_ostream dest(outputFile, errorCode);
	if (errorCode) {
		fprintf(stderr, "Could not open %s: %s\n", outputFile.c_str(), error.c_str());
		return errorCode.value();
	}

	//TODO: Use the "new" Module Pass Manager
	llvm::legacy::PassManager pass;
	if (targetMachine->addPassesToEmitFile(pass, dest, nullptr, llvm::CodeGenFileType::ObjectFile)) {
		fprintf(stderr, "Selected target can't emit object file\n");
		return 1;
	}

	pass.run(*module);

	dest.close();

	return 0;
}
