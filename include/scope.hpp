#pragma once
#include "location.hpp"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Function.h>
#include <map>

class Scope {
	private:
		std::map<std::string, llvm::AllocaInst *> variables;
		Scope *parent = nullptr;

	public:
		llvm::Function *const function;

	public:
		bool hasVariable(std::string varName);
		llvm::AllocaInst *createVariable(std::string varName, const yy::location *location = nullptr);
		llvm::AllocaInst *getVariable(std::string varName, const yy::location *location = nullptr);
		void emitLifetimeEnd();

		Scope(llvm::Function *Function) : function(Function) {};
		Scope(Scope *parent) : function(parent->function), parent(parent) {};
};
