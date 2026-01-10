#include "scope.hpp"
#include "cerror.hpp"
#include "ext.hpp"
#include "debug.hpp"

llvm::AllocaInst *FunctionScope::createVariable(std::string varName) {
	if (variables.count(varName))
		throw new CompilerError("Attempted to redefine variable: " + varName);

	llvm::IRBuilder<> entryBuilder(&function->getEntryBlock(), function->getEntryBlock().begin());
	llvm::AllocaInst *alloca = entryBuilder.CreateAlloca(llvm::Type::getInt16Ty(*LLVMContext), nullptr, DEBUG_TWINE(varName));

	variables.insert({varName, alloca});

	return alloca;
}

llvm::AllocaInst *FunctionScope::getVariable(std::string varName) {
	decltype(variables)::const_iterator it = variables.cend();
	if ((it = variables.find(varName)) == variables.cend())
		throw new CompilerError("Unknown variable referenced: " + varName);

	return it->second;
}
