#pragma once
#include "ast/operator.hpp"

namespace AST::Operators::Arithmetic {
	class Addition : public Operator {
		using Operator::Operator;
		public:
			llvm::Value *codegen(Scope *scope, llvm::Value *val) override;
	};
}
