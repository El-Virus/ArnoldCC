#pragma once
#include "ast/statement.hpp"
#include <cstdint>

namespace AST::Statements {
	class DeclareInt : public AST::Statement {
		private:
			std::string name;
			std::optional<int16_t> initialValue;

		public:
			DeclareInt(std::string Name) : name(Name) {};
			DeclareInt(std::string Name, int16_t IniVal) : name(Name), initialValue(IniVal) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
