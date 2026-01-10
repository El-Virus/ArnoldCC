#pragma once
#include "scope.hpp"
#include <llvm/IR/Value.h>
#include <variant>
#include <map>

class Operand {
	private:
		std::variant<int16_t, std::string, char *, llvm::Value *> Value;
	
	public:
		Operand(int16_t Value) : Value(Value) {}
		Operand(std::string Value) : Value(Value) {}
		Operand(char *Value) : Value(Value) {}

		llvm::Value *getValue(FunctionScope *scope);
};
