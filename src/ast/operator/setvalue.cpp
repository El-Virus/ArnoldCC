#include "ast/operator/setvalue.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *SetValue::codegen(Scope *scope, llvm::Value *base) {
		return operand->getValue(scope);
	}
}
