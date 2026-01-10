#pragma once
#include "ast/statement.hpp"
#include "ast/operand.hpp"

namespace AST::Statements {
	class Return : public AST::Statement {
		private:
			std::unique_ptr<Operand> value;

		public:
			Return(std::unique_ptr<Operand> Value) : value(std::move(Value)) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
