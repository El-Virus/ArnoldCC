#pragma once
#include "ast/statement.hpp"
#include "ast/operator.hpp"

namespace AST::Statements {
	class Operation : public AST::Statement {
		private:
			std::string operand;
			std::vector<std::unique_ptr<Operator>> operators;

		public:
			Operation(std::string Operand, std::vector<std::unique_ptr<Operator>> Operators)
				: operand(Operand), operators(std::move(Operators)) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
