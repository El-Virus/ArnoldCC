#include "ast/operator/div.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *Division::codegen(Scope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateSDiv(base, opval, DEBUG_TWINE("divop"));
	}
}
