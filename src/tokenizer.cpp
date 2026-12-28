#include <iostream>
#include <cctype>	// for std::isalpha, std::isalnum, std::isdigit, std::isspace
#include <cstdlib>  // for std::exit
#include <utility>  // for std::move
#include "../include/tokenizer.hpp"

Tokenizer::Tokenizer(std::string src) 
	: m_src(std::move(src)) {}

std::vector<Token> Tokenizer::tokenize() {
	std::vector<Token> tokens;
	while (peek().has_value()) {
		unsigned char c = static_cast<unsigned char>(peek().value());

		if (std::isalpha(c)) {
			std::string identifier = "";
			identifier += consume();
			while (peek().has_value() && std::isalnum(static_cast<unsigned char>(peek().value()))) {
				identifier += consume();
			}
			if (identifier == "exit") {
				tokens.push_back(Token{TokenType::EXIT, identifier});
			}
			else {
				std::cerr << "Invalid token: " << identifier << '\n';
				std::exit(EXIT_FAILURE);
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
			tokens.push_back(Token{TokenType::SEMI, ";"});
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
	if (ahead == 0 || m_src.length() <= (m_index + ahead - 1)) return std::nullopt;
	return m_src.at(m_index + ahead - 1);
}

char Tokenizer::consume() {
	return m_src.at(m_index++);
}