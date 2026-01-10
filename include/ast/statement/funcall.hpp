#pragma once
#include "ast/statement.hpp"
#include "ast/operand.hpp"

namespace AST::Statements {
	class FunctionCall : public AST::Statement {
		private:
			std::function<llvm::Function*()> ResolveCallee;
			std::vector<std::unique_ptr<Operand>> arguments;
			std::optional<std::string> returnVariable;

		public:
			FunctionCall(std::function<llvm::Function*()> Resolver, std::vector<std::unique_ptr<Operand>> Args)
				: ResolveCallee(Resolver), arguments(std::move(Args)) {};
			FunctionCall(std::function<llvm::Function*()> Resolver, std::vector<std::unique_ptr<Operand>> Args, std::string Return)
				: ResolveCallee(Resolver), arguments(std::move(Args)), returnVariable(Return) {};

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
