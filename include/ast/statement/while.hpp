#pragma once
#include "ast/statement.hpp"
#include "ast/operand.hpp"

namespace AST::Statements {
	class While : public AST::Statement {
		private:
			std::unique_ptr<Operand> condition;
			std::vector<std::unique_ptr<AST::Statement>> body;

		public:
			While(std::unique_ptr<Operand> Cond, std::vector<std::unique_ptr<AST::Statement>> Body)
				: condition(std::move(Cond)), body(std::move(Body)) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
