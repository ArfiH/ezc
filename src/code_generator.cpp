#include <iostream>
#include <vector>
#include <string>
#include "../include/code_generator.hpp"

std::string CodeGen::generateAsm() {
	std::string asmStr = R"(global _start

_start:
    mov rax, 60
    mov rdi, )";

    // Assuming the vector of tokens has atleast 2 elements and second token in always INT_LITERAL
    if (m_tokens[1].tokenType == TokenType::INT_LITERAL) {
    	asmStr.append(m_tokens[1].tokenValue);
    }

    asmStr.append("\n    syscall");
    return asmStr;
}