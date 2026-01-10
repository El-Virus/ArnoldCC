#pragma once
#include "ast/operand.hpp"

class Operator {
	protected:
		std::unique_ptr<Operand> operand;

	public:
		virtual ~Operator() = default;
		Operator(std::unique_ptr<Operand> operand) : operand(std::move(operand)) {}

		virtual llvm::Value *codegen(FunctionScope *scope, llvm::Value *val) = 0;
};
