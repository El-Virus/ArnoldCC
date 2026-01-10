#pragma once
#include "scope.hpp"
#include <variant>

namespace AST {
	typedef std::variant<
		llvm::Value *,
		llvm::ReturnInst *,
		llvm::AllocaInst *,
		llvm::StoreInst *,
		llvm::CallInst *,
		std::nullptr_t
	> statement_return_t;

	class Statement {
		public:
			virtual ~Statement() = default;

			virtual statement_return_t codegen(FunctionScope *scope) = 0;
	};
}
