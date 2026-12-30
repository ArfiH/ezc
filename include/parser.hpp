#pragma once

#include <vector>
#include <optional>
#include <cstddef>
#include "node.hpp"

class Parser {
public:
	explicit Parser(std::vector<Token> tokens);
	
	std::optional<Node::Expression> parseExpression();
	std::optional<Node::Exit> parseExit();
	std::optional<Node::Let> parseLet();
	std::optional<Node::Statement> parseStatement();
	std::optional<Node::Program> parseProgram();
	
private:
	std::size_t m_index = 0;
	const std::vector<Token> m_tokens;

	std::optional<Token> peek(std::size_t ahead = 0) const;
	Token consume();
};