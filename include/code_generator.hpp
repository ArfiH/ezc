#pragma once

#include <string>
#include <unordered_map>
#include <cstddef>
#include <ostream>

#include "node.hpp"

class CodeGen {
public:
	explicit CodeGen(const Node::Program &node) : m_node(node) {}
	std::string generateAsm();
	
private:
	struct Var {
		std::size_t stackLocation;
	};

	Node::Program m_node;
	std::unordered_map<std::string, Var> m_variables;
	std::size_t m_stackSize = 0;

	void generateProgram(std::ostream &output);
	void generateStatement(const Node::Statement &statement, std::ostream &output);
	void generateExit(const Node::Exit &exit, std::ostream &output);
	void generateLet(const Node::Let &let, std::ostream &output);
	void generateExpression(const Node::Expression &expression, std::ostream &output);
	void push(const std::string& value, std::ostream& output);
	void pop(const std::string& reg, std::ostream& output);
};