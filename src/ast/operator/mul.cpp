#include "ast/operator/mul.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *Multiplication::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateMul(base, opval, DEBUG_TWINE("mulop"));
	}
}
