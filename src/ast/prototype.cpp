#include "ast/prototype.hpp"
#include "ext.hpp"

namespace AST {
	llvm::Function *Prototype::codegen() {
		std::vector<llvm::Type *> functionArguments(arguments.size(), llvm::Type::getInt16Ty(*LLVMContext));
		llvm::Type *returnType = returns ? llvm::Type::getInt16Ty(*LLVMContext) : llvm::Type::getVoidTy(*LLVMContext);
		llvm::FunctionType *functionType = llvm::FunctionType::get(returnType, functionArguments, false);

		llvm::Function *function = llvm::Function::Create(functionType, llvm::Function::ExternalLinkage, name, module.get());

		unsigned i = 0;
		for (auto &argument : function->args())
			argument.setName(arguments[i++]);

		return function;
	}
}
