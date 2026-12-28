#include <iostream>
#include <vector>
#include <string>
#include "../include/code_generator.hpp"

std::string CodeGen::generateAsm() {
	std::string asmStr = R"(global _start

_start:
    mov rax, 60
    mov rdi, )";

    asmStr.append(m_node.expression.intLiteral.tokenValue);

    asmStr.append("\n    syscall");
    return asmStr;
}