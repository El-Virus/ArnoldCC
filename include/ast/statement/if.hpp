#pragma once
#include "ast/statement.hpp"
#include "ast/operand.hpp"

namespace AST::Statements {
	class If : public AST::Statement {
		private:
			std::unique_ptr<Operand> condition;
			std::vector<std::unique_ptr<AST::Statement>> thenBody, elseBody;

		public:
			If(std::unique_ptr<Operand> Cond, std::vector<std::unique_ptr<AST::Statement>> Then, std::vector<std::unique_ptr<AST::Statement>> Else)
				: condition(std::move(Cond)), thenBody(std::move(Then)), elseBody(std::move(Else)) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
