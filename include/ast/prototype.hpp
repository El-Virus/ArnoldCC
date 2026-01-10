#pragma once
#include <string>
#include <vector>

#include <llvm/IR/Function.h>

namespace AST {
	class Prototype {
		private:
			std::string name;
			std::vector<std::string> arguments;
			bool returns;

		public:
			Prototype(const std::string &Name, std::vector<std::string> Args, bool returns)
				: name(Name), arguments(std::move(Args)), returns(returns) {}

			llvm::Function *codegen();
			const std::string &getName() const { return name; }
	};
}
