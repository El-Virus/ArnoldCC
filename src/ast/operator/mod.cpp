#include "ast/operator/mod.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *Modulo::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateSRem(base, opval, DEBUG_TWINE("modop"));
	}
}
