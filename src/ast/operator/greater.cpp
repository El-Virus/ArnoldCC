#include "ast/operator/greater.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Comparison {
	llvm::Value *Greater::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateICmpSGT(base, opval, DEBUG_TWINE("cgtop"));
	}
}
