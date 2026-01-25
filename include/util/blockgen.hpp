#pragma once
#include "ast/statement.hpp"
#include "ext.hpp"
#include "scope.hpp"

inline AST::statement_return_t blockCodegen(const std::vector<std::unique_ptr<AST::Statement>> &body,
											llvm::Instruction *terminator, FunctionScope *scope) {
	for (auto &statement : body) {
		AST::statement_return_t ret = statement->codegen(scope);

		llvm::Instruction *instruction = AST::statementReturnToInstruction(ret);
		if (instruction != nullptr && instruction->isTerminator()) {
			if (terminator != nullptr)
				terminator->deleteValue();

			return ret;
		}
	}

	if (terminator != nullptr)
		IRBuilder->Insert(terminator);

	return terminator;
}
