#include "ast/statement/declint.hpp"
#include "ext.hpp"

namespace AST::Statements {
	statement_return_t DeclareInt::codegen(Scope *scope) {
		llvm::Value *value = nullptr;
		if (initialValue.has_value())
			value = initialValue->get()->getValue(scope);

		llvm::AllocaInst *alloca = scope->createVariable(name, &meta.location);

		if (value != nullptr)
			IRBuilder->CreateStore(value, alloca);

		return alloca;
	}
}
