#include "ast/operator/add.hpp"
#include "ext.hpp"
#include "debug.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *Addition::codegen(FunctionScope *scope, llvm::Value *base) {
		llvm::Value *opval = operand->getValue(scope);
		return IRBuilder->CreateAdd(base, opval, DEBUG_TWINE("addop"));
	}
}
