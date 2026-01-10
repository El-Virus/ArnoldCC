#include "ast/function.hpp"
#include "ext.hpp"
#include "debug.hpp"
#include <llvm/IR/Verifier.h>
#include <variant>

namespace AST {
	llvm::Function *Function::codegen() {
		llvm::Function *function = module->getFunction(prototype->getName());

		if (!function)
			function = prototype->codegen();

		if (!function)
			return nullptr;
		
		scope = new FunctionScope(function);

		llvm::BasicBlock *entryBlock = llvm::BasicBlock::Create(*LLVMContext, DEBUG_TWINE("entry"), function);
		IRBuilder->SetInsertPoint(entryBlock);

		for (auto &argument : function->args()) {
			llvm::AllocaInst *alloca = scope->createVariable(argument.getName().str());

			IRBuilder->CreateStore(&argument, alloca);
		}

		statement_return_t ret;
		for (auto &statement : body)
			ret = statement->codegen(scope);

		if (!std::holds_alternative<llvm::ReturnInst *>(ret)) {
			if (function->getReturnType()->isVoidTy()) {
				IRBuilder->CreateRetVoid();
			} else /*if (TheFunction->getReturnType()->isIntegerTy())*/ {
				IRBuilder->CreateRet(llvm::ConstantInt::get(*LLVMContext, llvm::APInt(16, 0, true)));
			}
		}

		if (llvm::verifyFunction(*function, &llvm::errs())) {
			function->eraseFromParent();
			delete scope;
			return nullptr;
		}

		functionPassManager->run(*function, *functionAnalysisManager);

		delete scope;
		return function;
	}
}
