#include <iostream>
#include <cctype>	// for std::isalpha, std::isalnum, std::isdigit, std::isspace
#include <cstdlib>  // for std::exit
#include "../include/tokenizer.hpp"

Tokenizer::Tokenizer(const std::string &src) 
	: m_src(src) {}

std::vector<Token> Tokenizer::tokenize() {
	std::vector<Token> vec;
	size_t size = m_src.length();
	size_t i = 0;

	while (i < size) {
		unsigned char c = m_src[i];
		if (std::isalpha(c)) {
			std::string identifier = "";
			while (i < size && std::isalnum(static_cast<unsigned char>(m_src[i]))) {
				identifier += m_src[i];
				i++;
			}
			if (identifier == "return") {
				vec.push_back(Token{TokenType::RETURN, identifier});
			}
			else {
				std::cerr << "Invalid token: " << identifier << '\n';
				std::exit(EXIT_FAILURE);
			}
		}
		else if (std::isspace(c)) {
			i++;
		}
		else if (c == ';') {
			vec.push_back(Token{TokenType::SEMI, ";"});
			i++;
		}
		else if (std::isdigit(c)) {
			std::string intLiteral = "";
			while (i < size && std::isdigit(static_cast<unsigned char>(m_src[i]))) {
				intLiteral += m_src[i];
				i++;
			}
			vec.push_back(Token{TokenType::INT_LITERAL, intLiteral});
		}
		else {
			std::cerr << "Invalid token: " << m_src[i] << '\n';
			std::exit(EXIT_FAILURE);
		}
	}
	return vec;
}
