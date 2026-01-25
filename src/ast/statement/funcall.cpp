#include "ast/statement/funcall.hpp"
#include "ext.hpp"
#include "cerror.hpp"
#include "debug.hpp"

namespace AST::Statements {
	statement_return_t FunctionCall::codegen(FunctionScope *scope) {
		llvm::Function *callee = ResolveCallee();
		if (!callee)
			throw new CompilerError("Unknown function (" + callee->getName().str() + ") referenced");

		if (callee->arg_size() != arguments.size())
			throw new CompilerError("Incorrect # of arguments passed (to " + callee->getName().str() + ")");

		if (returnVariable.has_value() && callee->getReturnType()->isVoidTy())
			throw new CompilerError("Attempting to store return value of void function (" + callee->getName().str() + ")");

		size_t arguments_sz = arguments.size();
		std::vector<llvm::Value *> argumentVector(arguments_sz);
		for (size_t i = 0; i < arguments_sz; ++i)
			argumentVector[i] = arguments[i]->getValue(scope);

		llvm::CallInst *call = IRBuilder->CreateCall(callee, argumentVector, DEBUG_TWINE(callee->getReturnType()->isVoidTy() ? "" : "callret"));

		if (returnVariable.has_value()) {
			llvm::AllocaInst *alloca = scope->getVariable(*returnVariable);
			IRBuilder->CreateStore(call, alloca);
		}

		return call;
	}
}
