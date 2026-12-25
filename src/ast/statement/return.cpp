#include "ast/statement/return.hpp"
#include "cerror.hpp"
#include "ext.hpp"

namespace AST::Statements {
	statement_return_t Return::codegen(Scope *scope) {
		if (scope->function->getReturnType()->isVoidTy())
			throw new CompilerError("Return statement in void function", &meta.location);

		return IRBuilder->CreateRet(value->getValue(scope));
	}
}
