#pragma once
#include "ast/statement.hpp"
#include "ast/operand.hpp"
#include <cstdint>

namespace AST::Statements {
	class DeclareInt : public AST::Statement {
		private:
			std::string name;
			std::optional<std::unique_ptr<Operand>> initialValue;

		public:
			DeclareInt(std::string Name) : name(Name) {};
			DeclareInt(std::string Name, std::unique_ptr<Operand> IniVal) : name(Name), initialValue(std::move(IniVal)) {}

			statement_return_t codegen(FunctionScope *scope) override;
	};
}
