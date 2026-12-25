#pragma once
#include "scope.hpp"
#include "meta.hpp"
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

	inline llvm::Instruction *statementReturnToInstruction(AST::statement_return_t statementReturn) {
		return std::visit([](auto&& arg) -> llvm::Instruction* {
			using T = std::decay_t<decltype(arg)>;
			if constexpr (std::is_base_of_v<llvm::Instruction, std::remove_pointer_t<T>>) {
				return arg;
			} else {
				return nullptr;
			}
		}, statementReturn);
	}

	class Statement : public MetaContainer {
		public:
			virtual ~Statement() = default;

			virtual statement_return_t codegen(Scope *scope) = 0;
	};
}
