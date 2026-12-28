#pragma once

#include <string>
#include "node.hpp"

class CodeGen {
public:
	explicit CodeGen(const Node::Exit &node) : m_node(node) {}
	std::string generateAsm();

private:
	Node::Exit m_node;
	std::string m_output;
};