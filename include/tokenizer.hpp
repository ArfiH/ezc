#pragma once

#include <string>
#include <vector>

enum class TokenType {
	RETURN,			// 0 
	INT_LITERAL,	// 1
	SEMI			// 2
};

struct Token {
	TokenType tokenType;	
	std::string tokenValue;
};

class Tokenizer {
public:
	explicit Tokenizer(const std::string& src);
	std::vector<Token> tokenize(); 
private:
	std::string m_src;
};