#include "ast/operator/and.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Logic {
	llvm::Value *And::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateAnd(base, opval, DEBUG_TWINE("landop"));
	}
}
