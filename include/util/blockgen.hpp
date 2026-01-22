#pragma once
#include "ast/statement.hpp"
#include "ext.hpp"
#include "scope.hpp"

inline AST::statement_return_t blockCodegen(const std::vector<std::unique_ptr<AST::Statement>> &body,
											AST::statement_return_t terminator, FunctionScope *scope) {
	llvm::Instruction *terminatorInstruction = AST::statementReturnToInstruction(terminator);

	for (auto &statement : body) {
		AST::statement_return_t ret = statement->codegen(scope);

		llvm::Instruction *instruction = AST::statementReturnToInstruction(ret);
		if (instruction != nullptr && instruction->isTerminator()) {
			if (terminatorInstruction != nullptr)
				terminatorInstruction->deleteValue();

			return ret;
		}
	}

	if (terminatorInstruction != nullptr)
		IRBuilder->Insert(terminatorInstruction);

	return terminator;
}
