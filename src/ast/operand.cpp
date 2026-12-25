#include "ast/operand.hpp"
#include "ext.hpp"
#include "debug.hpp"

llvm::Value *Operand::getValue(Scope *scope) {
	if (std::holds_alternative<int16_t>(Value)) {
		return llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, std::get<int16_t>(Value), true));
	} else if (std::holds_alternative<std::string>(Value)) {
		std::string name = std::get<std::string>(Value);
		llvm::AllocaInst *alloca = scope->getVariable(name, &meta.location);

		return IRBuilder->CreateLoad(llvm::Type::getInt16Ty(*LLVMContext), alloca, DEBUG_TWINE(name));
	} else if (std::holds_alternative<char *>(Value)) {
		char *str = std::get<char *>(Value);

		llvm::Value *value = IRBuilder->CreateGlobalStringPtr(str, DEBUG_TWINE("strlit"), 1);

		free(str);

		Value = value;
		return value;
	} else /*if (std::holds_alternative<llvm::Value *>(Value))*/ {
		return std::get<llvm::Value *>(Value);
	}
}
