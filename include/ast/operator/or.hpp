#pragma once
#include "ast/operator.hpp"

namespace AST::Operators::Logic {
	class Or : public Operator {
		using Operator::Operator;
		public:
			llvm::Value *codegen(FunctionScope *scope, llvm::Value *val) override;
	};
}
