#include "ast/statement/funcall.hpp"
#include "ext.hpp"
#include "cerror.hpp"
#include "debug.hpp"

namespace AST::Statements {
	statement_return_t FunctionCall::codegen(FunctionScope *scope) {
		llvm::Function *callee = ResolveCallee();
		if (!callee)
			throw new CompilerError("Unknown function referenced");

		if (callee->arg_size() != arguments.size())
			throw new CompilerError("Incorrect # of arguments passed");

		size_t arguments_sz = arguments.size();
		std::vector<llvm::Value *> argumentVector(arguments_sz);
		for (size_t i = 0; i < arguments_sz; ++i)
			argumentVector[i] = arguments[i]->getValue(scope);

		llvm::CallInst *call = IRBuilder->CreateCall(callee, argumentVector, DEBUG_TWINE("callret"));

		if (returnVariable.has_value()) {
			llvm::AllocaInst *alloca = scope->getVariable(*returnVariable);
			IRBuilder->CreateStore(call, alloca);
		}

		return call;
	}
}
