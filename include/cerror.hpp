#pragma once
#include "location.hpp"

#include <stdexcept>
#include <string>
#include <iostream>

class CompilerError : public std::runtime_error {
	private:
		const yy::location *location = nullptr;

	public:
		CompilerError(std::string message) : std::runtime_error(message) {}
		CompilerError(std::string message, const yy::location *location) : std::runtime_error(message), location(location) {}

		const yy::location* where() const noexcept { return location; }
};
