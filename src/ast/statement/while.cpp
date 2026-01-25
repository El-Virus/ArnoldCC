#include "ast/statement/while.hpp"
#include "util/blockgen.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Statements {
	statement_return_t While::codegen(Scope *scope) {
		llvm::Value *loopCondition = condition->getValue(scope);
		if (!loopCondition)
			return nullptr;

		Scope *bodyScope = new Scope(scope);

		loopCondition = IRBuilder->CreateICmpNE(loopCondition, llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0)), DEBUG_TWINE("loopcond"));

		llvm::BasicBlock *loopBasicBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("loop"), scope->function);
		llvm::BasicBlock *afterBasickBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("afterloop"), scope->function);

		IRBuilder->CreateCondBr(loopCondition, loopBasicBlock, afterBasickBlock);

		IRBuilder->SetInsertPoint(loopBasicBlock);
		llvm::Instruction *last = blockCodegen(body, nullptr, bodyScope);

		//TODO: Contemplate if we want to emit a warning if this is the case
		if (last == nullptr || !last->isTerminator()) {
			loopCondition = condition->getValue(scope);
			if (!loopCondition)
				return nullptr;

			loopCondition = IRBuilder->CreateICmpNE(loopCondition, llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0)), DEBUG_TWINE("loopcond"));

			IRBuilder->CreateCondBr(loopCondition, loopBasicBlock, afterBasickBlock);
		}
		IRBuilder->SetInsertPoint(afterBasickBlock);
		bodyScope->emitLifetimeEnd();

		delete bodyScope;
		return nullptr;
	}
}
