#include "ast/statement/declint.hpp"
#include "ext.hpp"

namespace AST::Statements {
	statement_return_t DeclareInt::codegen(FunctionScope *scope) {
		llvm::AllocaInst *alloca = scope->createVariable(name);

		if (initialValue.has_value())
			IRBuilder->CreateStore(llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, *initialValue, true)), alloca);

		return alloca;
	}
}
