#include "ast/statement/if.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Statements {
	statement_return_t If::codegen(FunctionScope *scope) {
		llvm::Value *conditionValue = condition->getValue(scope);
		if (!conditionValue)
			return nullptr;

		conditionValue = IRBuilder->CreateICmpNE(conditionValue, llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0)), DEBUG_TWINE("ifcond"));

		llvm::BasicBlock *thenBasicBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("then"), scope->function);
		llvm::BasicBlock *elseBasicBlock = nullptr;
		llvm::BasicBlock *mergeBasicBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("ifend"));
		if (elseBody.empty()) {
			IRBuilder->CreateCondBr(conditionValue, thenBasicBlock, mergeBasicBlock);
		} else {
			elseBasicBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("else"));

			IRBuilder->CreateCondBr(conditionValue, thenBasicBlock, elseBasicBlock);
		}

		IRBuilder->SetInsertPoint(thenBasicBlock);
		for (auto &statement : thenBody)
			statement->codegen(scope);
		IRBuilder->CreateBr(mergeBasicBlock);

		if (!elseBody.empty()) {
			scope->function->insert(scope->function->end(), elseBasicBlock);

			IRBuilder->SetInsertPoint(elseBasicBlock);
			for (auto &statement : elseBody)
				statement->codegen(scope);
			IRBuilder->CreateBr(mergeBasicBlock);
		}

		scope->function->insert(scope->function->end(), mergeBasicBlock);
		IRBuilder->SetInsertPoint(mergeBasicBlock);

		return nullptr;
	}
}