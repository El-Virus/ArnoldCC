#include "ast/function.hpp"
#include "util/blockgen.hpp"
#include "ext.hpp"
#include "cerror.hpp"
#include "debug.hpp"
#include <llvm/IR/Verifier.h>
#include <variant>

namespace AST {
	llvm::Function *Function::codegen() {
		llvm::Function *function = module->getFunction(prototype->getName());

		if (!function)
			function = prototype->codegen();

		if (!function)
			return nullptr;

		scope = new Scope(function);

		llvm::BasicBlock *entryBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("entry"), function);
		IRBuilder->SetInsertPoint(entryBlock);

		for (auto &argument : function->args()) {
			//TODO: Track argument locations
			llvm::AllocaInst *alloca = scope->createVariable(argument.getName().str());

			IRBuilder->CreateStore(&argument, alloca);
		}

		llvm::Value *returnValue = nullptr;
		if (function->getReturnType()->isIntegerTy())
			returnValue = llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0, true));

		blockCodegen(body, llvm::ReturnInst::Create(*LLVMContext, returnValue), scope);

		if (llvm::verifyFunction(*function, &llvm::errs())) {
#ifdef DEBUG
			function->dump();
#endif
			function->eraseFromParent();
			delete scope;
			throw new CompilerError("Error while verifying function");
		}

		functionPassManager->run(*function, *functionAnalysisManager);

		delete scope;
		return function;
	}
}
