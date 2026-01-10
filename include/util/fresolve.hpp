#pragma once
#include <llvm/IR/Function.h>

std::function<llvm::Function*()> getFunctionResolver(std::string Name);
std::function<llvm::Function*()> getExternResolver(std::string Name);
