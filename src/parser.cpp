#include <iostream>
#include <utility>
#include "../include/parser.hpp"

Parser::Parser(std::vector<Token> tokens) 
	: m_tokens(std::move(tokens)) {}

std::optional<Token> Parser::peek(std::size_t ahead) const {
	if (ahead == 0 || m_tokens.size() <= m_index + ahead - 1) {
		return std::nullopt;
	}

	return m_tokens.at(m_index + ahead - 1);
}

Token Parser::consume() {
	return m_tokens.at(m_index++);
}

std::optional<Node::Expression> Parser::parseExpression() {
	if(peek().has_value() && peek().value().tokenType == TokenType::INT_LITERAL) {
		Token intLiteral = consume();
		return Node::Expression{intLiteral};
	}
	
	return std::nullopt;
}

std::optional<Node::Exit> Parser::parse() {
	auto token = peek();
	if (!token.has_value() || token.value().tokenType != TokenType::EXIT) {
		return std::nullopt;
	}

	consume();

	auto expr = parseExpression();
	if (!expr.has_value()) {
		return std::nullopt;
	} 

	auto semi = peek();
	if (!semi.has_value() || semi.value().tokenType != TokenType::SEMI) {
		return std::nullopt;
	}

	consume();

	return Node::Exit{expr.value()};
}