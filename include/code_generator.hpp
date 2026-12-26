#pragma once

#include <string>
#include <vector>
#include "tokenizer.hpp"

class CodeGen {
public:
	explicit CodeGen(const std::vector<Token> &tokens) : m_tokens(tokens) {}
	std::string generateAsm();

private:
	std::vector<Token> m_tokens;
	std::string m_output;
};