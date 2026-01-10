#pragma once
#include <exception>
#include <string>
#include <iostream>

class CompilerError : public std::exception {
	private:
		std::string message;

	public:
		CompilerError(std::string message) : message(message) {}

		const char* what() const noexcept { return message.c_str(); }
};
