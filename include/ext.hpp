#pragma once

#include <memory>

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/PassManager.h>

extern std::unique_ptr<llvm::LLVMContext> LLVMContext;
extern std::unique_ptr<llvm::Module> module;
extern std::unique_ptr<llvm::IRBuilder<>> IRBuilder;
extern std::unique_ptr<llvm::FunctionPassManager> functionPassManager;
extern std::unique_ptr<llvm::FunctionAnalysisManager> functionAnalysisManager;

#include "ast/function.hpp"

extern std::vector<std::unique_ptr<AST::Function>> program;
