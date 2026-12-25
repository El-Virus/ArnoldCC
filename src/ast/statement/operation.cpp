#include "ast/statement/operation.hpp"
#include "ext.hpp"

namespace AST::Statements {
	statement_return_t Operation::codegen(Scope *scope) {
		llvm::AllocaInst *alloca = scope->getVariable(operand, &meta.location);

		llvm::Value *value = llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0, true));

		for (auto &op : operators)
			value = op->codegen(scope, value);

		return IRBuilder->CreateStore(value, alloca);
	}
}
