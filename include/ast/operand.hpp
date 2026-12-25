#pragma once
#include "scope.hpp"
#include "meta.hpp"
#include <llvm/IR/Value.h>
#include <variant>

class Operand : public AST::MetaContainer {
	private:
		std::variant<int16_t, std::string, char *, llvm::Value *> Value;

	public:
		Operand(int16_t Value) : Value(Value) {}
		Operand(std::string Value) : Value(Value) {}
		Operand(char *Value) : Value(Value) {}

		llvm::Value *getValue(Scope *scope);
};
