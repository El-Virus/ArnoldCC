#include "ast/operator/setvalue.hpp"

namespace AST::Operators::Arithmetic {
	llvm::Value *SetValue::codegen(FunctionScope *scope, llvm::Value *base) {
		return operand->getValue(scope);
	}
}
