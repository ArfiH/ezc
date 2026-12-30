#include <iostream>
#include <cctype>	// for std::isalpha, std::isalnum, std::isdigit, std::isspace
#include <cstdlib>  // for std::exit
#include <utility>  // for std::move
#include "../include/tokenizer.hpp"

Tokenizer::Tokenizer(std::string src) 
	: m_src(std::move(src)) {}

std::string Tokenizer::tokenTypeToString(TokenType type) const {
    switch (type) {
        case TokenType::EXIT:
            return "EXIT";
        case TokenType::INT_LITERAL:
            return "INT_LITERAL";
        case TokenType::SEMI:
            return ";";
        case TokenType::LET:
            return "LET";
        case TokenType::IDENT:
            return "IDENT";
        case TokenType::EQ:
            return "=";
        case TokenType::OPEN_PAREN:
            return "(";
        case TokenType::CLOSE_PAREN:
            return ")";
    }
    return "UNKNOWN";
}

std::vector<Token> Tokenizer::tokenize() {
	std::vector<Token> tokens;
	while (peek().has_value()) {
		unsigned char c = static_cast<unsigned char>(peek().value());

		if (std::isalpha(c)) {
			std::string text = "";
			text += consume();
			while (peek().has_value() && std::isalnum(static_cast<unsigned char>(peek().value()))) {
				text += consume();
			}
			if (text == "exit") {
				tokens.push_back(Token{TokenType::EXIT, text});
			}
			else if (text == "let") {
				tokens.push_back(Token{TokenType::LET, text});
			}
			else {
				tokens.push_back(Token{TokenType::IDENT, text});
			}
		}
		else if (std::isdigit(c)) {
			std::string intLiteral = "";
			intLiteral += consume();
			while (peek().has_value() && std::isdigit(static_cast<unsigned char>(peek().value()))) {
				intLiteral += consume();
			}
			tokens.push_back(Token{TokenType::INT_LITERAL, intLiteral});
		}
		else if (std::isspace(c)) {
			consume();
		}
		else if (c == ';') {
			tokens.push_back(Token{TokenType::SEMI, "SEMI"});
			consume();
		}
		else if (c == '=') {
			tokens.push_back(Token{TokenType::EQ, "EQ"});
			consume();
		}
		else if (c == '(') {
			tokens.push_back(Token{TokenType::OPEN_PAREN, "OPEN_PAREN"});
			consume();
		}
		else if (c == ')') {
			tokens.push_back(Token{TokenType::CLOSE_PAREN, "CLOSE_PAREN"});
			consume();
		}
		else {
			std::cerr << "Invalid token: " << c << '\n';
			std::exit(EXIT_FAILURE);
		}
	}
	return tokens;
}

std::optional<char> Tokenizer::peek(std::size_t ahead) const {
	if (m_index + ahead >= m_src.length()) return std::nullopt;
	return m_src.at(m_index + ahead);
}

char Tokenizer::consume() {
	return m_src.at(m_index++);
}