#include <iostream>
#include <ostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

#include "../include/code_generator.hpp"

std::string CodeGen::generateAsm() {
    std::stringstream asmStr;
	asmStr << R"(global _start

_start:
)";

    generateProgram(asmStr);
    return asmStr.str();
}

void CodeGen::generateProgram(std::ostream &output) {
    for (const Node::Statement& statement : m_node.statements) {
        generateStatement(statement, output);
    }
}

void CodeGen::generateStatement(const Node::Statement &stmnt, std::ostream &output) {
    if (const auto* exitNode = std::get_if<Node::Exit>(&stmnt.statement)) {
        generateExit(*exitNode, output);
    }
    else if (const auto* letNode = std::get_if<Node::Let>(&stmnt.statement)) {
        generateLet(*letNode, output);
    }
}

void CodeGen::generateExit(const Node::Exit &exitNode, std::ostream &output) {
    generateExpression(exitNode.exitExpr, output);
    output << "    mov rax, 60\n";
    output << "    pop rdi\n";
    output << "    syscall\n";
}

void CodeGen::generateExpression(const Node::Expression &expression, std::ostream &output) {
    if (const auto* intNode = std::get_if<Node::ExpressionIntLiteral>(&expression.expr)) {
        push(intNode->intLiteral.tokenValue, output);
    }
    else if (const auto* identNode = std::get_if<Node::ExpressionIdentifier>(&expression.expr)) {
        const std::string &identName = identNode->identifier.tokenValue;
        if (!m_variables.contains(identName)) {
            std::cerr << "Error: Undeclared identifier " << identName << ".\n";
            std::exit(EXIT_FAILURE);
        }

        std::size_t stackLocation = m_variables.at(identName).stackLocation;
        std::size_t offset = (m_stackSize - stackLocation - 1) * 8;
        output << "    mov rax, [rsp + " << offset << "]\n";
        push("rax", output);
    }
}

void CodeGen::generateLet(const Node::Let &letExpr, std::ostream &output) {
    const Token &identifier = letExpr.identifier;
    const Node::Expression &expression = letExpr.letExpr;
    if (m_variables.contains(identifier.tokenValue)) {
        std::cerr << identifier.tokenValue << " is already defined.\n";
        std::exit(EXIT_FAILURE);
    }
    generateExpression(expression, output);
    m_variables[identifier.tokenValue] = Var{m_stackSize - 1};
}


void CodeGen::push(const std::string &value, std::ostream &output) {
    output << "push " << value << '\n';
    m_stackSize++;
}

void CodeGen::pop(const std::string& reg, std::ostream &output) {
    if (m_stackSize == 0) {
        throw std::logic_error("Code generation stack underflow");
    }
    output << "pop " << reg << '\n';
    m_stackSize--;
}