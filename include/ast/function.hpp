#pragma once
#include "ast/prototype.hpp"
#include "ast/statement.hpp"
#include "scope.hpp"

namespace AST {
	class Function {
		private:
			std::unique_ptr<AST::Prototype> prototype;
			std::vector<std::unique_ptr<AST::Statement>> body;
			FunctionScope *scope;

		public:
			Function(std::unique_ptr<AST::Prototype> Proto, std::vector<std::unique_ptr<AST::Statement>> Body)
				: prototype(std::move(Proto)), body(std::move(Body)) {}

			llvm::Function *codegen();
			const std::string &getName() const { return prototype->getName(); }
	};
}
