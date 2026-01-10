#include "ast/operator/or.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Logic {
	llvm::Value *Or::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateOr(base, opval, DEBUG_TWINE("lorop"));
	}
}
