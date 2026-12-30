#include <iostream>
#include <utility>
#include "../include/parser.hpp"

Parser::Parser(std::vector<Token> tokens) 
	: m_tokens(std::move(tokens)) {}

std::optional<Token> Parser::peek(std::size_t ahead) const {
	if (m_index + ahead >= m_tokens.size()) {
		return std::nullopt;
	}

	return m_tokens.at(m_index + ahead);
}

Token Parser::consume() {
	return m_tokens.at(m_index++);
}

std::optional<Node::Expression> Parser::parseExpression() {
	if(peek().has_value()) {
		if (peek().value().tokenType == TokenType::INT_LITERAL) {
			Token intLiteral = consume();
			return Node::Expression{
				Node::ExpressionIntLiteral{intLiteral}
			};
		}
		else if (peek().value().tokenType == TokenType::IDENT) {
			Token identifier = consume();
			return Node::Expression{
				Node::ExpressionIdentifier{identifier}
			};
		}
	}
	
	return std::nullopt;
}

std::optional<Node::Exit> Parser::parseExit() {
	auto token = peek();
	if (!token.has_value() || token.value().tokenType != TokenType::EXIT) {
		return std::nullopt;
	}

	consume();
	
	auto openParen = peek();
	if (!openParen.has_value() ||openParen.value().tokenType != TokenType::OPEN_PAREN) {
		return std::nullopt;
	}

	consume();

	auto expr = parseExpression();
	if (!expr.has_value()) {
		return std::nullopt;
	} 

	auto closeParen = peek();
	if (!closeParen.has_value() || closeParen.value().tokenType != TokenType::CLOSE_PAREN) {
		return std::nullopt;
	}

	consume();

	auto semi = peek();
	if (!semi.has_value() || semi.value().tokenType != TokenType::SEMI) {
		return std::nullopt;
	}

	consume();

	return Node::Exit{expr.value()};
}

std::optional<Node::Let> Parser::parseLet() {
	auto letKeyword = peek();
	if (!letKeyword.has_value() || letKeyword.value().tokenType != TokenType::LET) {
		return std::nullopt;
	}

	consume();

	auto ident = peek();
	if (!ident.has_value() || ident.value().tokenType != TokenType::IDENT) {
		return std::nullopt;
	}

	consume();

	auto eq = peek();
	if (!eq.has_value() || eq.value().tokenType != TokenType::EQ) {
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

	return Node::Let{ident.value(), expr.value()};
}

std::optional<Node::Statement> Parser::parseStatement() {
	auto keyword = peek();
	if (!keyword.has_value()) {
		return std::nullopt;
	}

	if (keyword.value().tokenType == TokenType::EXIT) {
		auto exit = parseExit();
		if (!exit.has_value()) {
			return std::nullopt;
		}

		return Node::Statement{exit.value()};
	}

	if (keyword.value().tokenType == TokenType::LET) {
		auto let = parseLet();
		if (!let.has_value()) {
			return std::nullopt;
		}

		return Node::Statement{let.value()};
	}
	return std::nullopt;
}

std::optional<Node::Program> Parser::parseProgram() {
	std::vector<Node::Statement> statements;
	auto keyword = peek();

	while (peek().has_value()) {
		auto stmnt = parseStatement();
		if (!stmnt.has_value()) {
			return std::nullopt;
		}
		statements.push_back(stmnt.value());
	}
	return Node::Program{statements};
}