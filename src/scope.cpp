#include "scope.hpp"
#include "cerror.hpp"
#include "ext.hpp"
#include "debug.hpp"
#include <llvm/IR/Intrinsics.h>

bool Scope::hasVariable(std::string varName) {
	if (variables.count(varName))
		return true;

	if (parent == nullptr)
		return false;

	return parent->hasVariable(varName);
}

llvm::AllocaInst *Scope::createVariable(std::string varName) {
	if (hasVariable(varName))
		throw new CompilerError("Attempted to redefine variable: " + varName);

	llvm::IntegerType *allocaType = llvm::Type::getInt16Ty(*LLVMContext);

	llvm::IRBuilder<> entryBuilder(&function->getEntryBlock(), function->getEntryBlock().begin());
	llvm::AllocaInst *alloca = entryBuilder.CreateAlloca(allocaType, nullptr, DEBUG_TWINE(varName));

	llvm::Function *lfs = llvm::Intrinsic::getDeclaration(module.get(), llvm::Intrinsic::lifetime_start, { llvm::PointerType::get(allocaType, 0) });
	IRBuilder->CreateCall(lfs, { llvm::ConstantInt::get(*LLVMContext, llvm::APInt(64, allocaType->getScalarSizeInBits(), true)), alloca });

	variables.insert({varName, alloca});

	return alloca;
}

llvm::AllocaInst *Scope::getVariable(std::string varName) {
	decltype(variables)::const_iterator it = variables.cend();
	if ((it = variables.find(varName)) != variables.cend())
		return it->second;

	if (parent == nullptr)
		throw new CompilerError("Unknown variable referenced: " + varName);

	return parent->getVariable(varName);
}

void Scope::emitLifetimeEnd() {
	llvm::Function *intrinsicLifetimeEnd = llvm::Intrinsic::getDeclaration(module.get(), llvm::Intrinsic::lifetime_end, {
		llvm::PointerType::get(llvm::Type::getInt16Ty(*LLVMContext), 0) });
	
	for (auto const& variable : variables)
		IRBuilder->CreateCall(intrinsicLifetimeEnd, {
			llvm::ConstantInt::get(*LLVMContext, llvm::APInt(64, llvm::Type::getInt16Ty(*LLVMContext)->getScalarSizeInBits(), true)), variable.second });
}
