#pragma once
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Function.h>
#include <map>

class FunctionScope {
	private:
		std::map<std::string, llvm::AllocaInst *> variables;

	public:
		llvm::Function *const function;

	public:
		llvm::AllocaInst *createVariable(std::string varName);
		llvm::AllocaInst *getVariable(std::string varName);

		FunctionScope(llvm::Function *Function) : function(Function) {};
};
