#pragma once

#include <string>
#include <vector>
#include <optional>
#include <cstddef>

enum class TokenType {
	EXIT,			// 0 
	INT_LITERAL,	// 1
	SEMI			// 2
};

struct Token {
	TokenType tokenType;	
	std::string tokenValue;
};

class Tokenizer {
public:
	explicit Tokenizer(std::string src);
	std::vector<Token> tokenize(); 

private:
	const std::string m_src;
	std::size_t m_index = 0;

	std::optional<char> peek(std::size_t ahead = 1) const;	
	char consume();
};