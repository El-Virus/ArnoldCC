#include "util/fresolve.hpp"
#include "ext.hpp"

llvm::Function *resolveFunction(std::string name) {
	if (llvm::Function *function = module->getFunction(name))
		return function;

	for (auto &function : program) {
		if (function->getName() == name)
			return function->codegen();
	}

	return nullptr;
}
std::function<llvm::Function*()> getFunctionResolver(std::string Name) { return [Name]() { return resolveFunction(Name); }; };

static llvm::Function *read, *print_char, *print_int;
llvm::Function *resolveExtern(std::string name) {
	if (name == "__read") {
		if (!read)
			read = llvm::Function::Create(	llvm::FunctionType::get(llvm::Type::getInt16Ty(*LLVMContext), {}, false),
											llvm::Function::ExternalLinkage, "__read", module.get());
		return read;
	} else if (name == "__print_char") {
		if (!print_char)
			print_char = llvm::Function::Create(llvm::FunctionType::get(
					llvm::Type::getInt16Ty(*LLVMContext),
					{ static_cast<llvm::Type *>(llvm::PointerType::get(llvm::Type::getInt8Ty(*LLVMContext), 1)) }, false),
				llvm::Function::ExternalLinkage, "__print_char", module.get());
		return print_char;
	} else if (name == "__print_int") {
		if (!print_int)
			print_int = llvm::Function::Create(llvm::FunctionType::get(
					llvm::Type::getInt16Ty(*LLVMContext), { llvm::Type::getInt16Ty(*LLVMContext) }, false),
				llvm::Function::ExternalLinkage, "__print_int", module.get());
		return print_int;
	}
	return nullptr;
}
std::function<llvm::Function*()> getExternResolver(std::string Name) { return [Name]() { return resolveExtern(Name); }; };
