#include "ast/operator/equal.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Comparison {
	llvm::Value *Equal::codegen(Scope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateICmpEQ(base, opval, DEBUG_TWINE("ceqop"));
	}
}
