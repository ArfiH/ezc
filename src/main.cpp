#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <string>
#include <vector>
#include "../include/tokenizer.hpp"
#include "../include/parser.hpp"
#include "../include/code_generator.hpp"

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::EXIT:
            return "EXIT";
        case TokenType::INT_LITERAL:
            return "INT_LITERAL";
        case TokenType::SEMI:
            return "SEMI";
    }
    return "UNKNOWN";
}

int main(int argc, char* argv[]) {
    std::cout << "EZC Compiler v0.1.0\n";
    std::cout << "Compiler initialized successfully!\n";

    if (argc < 2) {
        std::cerr << "Usage: ./build/ezc <source-file>\n";
        return EXIT_FAILURE;
    }
    std::string filename = argv[1];
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return EXIT_FAILURE;
    }
    std::stringstream buffer;
    buffer << in.rdbuf(); // Read the entire file buffer into the stringstream

    std::string content = buffer.str(); // Extract the full string
    std::cout << content;

    in.close();

    // Converting source code to vector of tokens
    Tokenizer tokenizer(content);
    std::vector<Token> vec = tokenizer.tokenize(); 
    std::cout << '\n';
    for (const Token& token : vec) {
        std::cout << tokenTypeToString(token.tokenType) << '\t' << token.tokenValue << '\n';     
    }

    // Parse tokens
    Parser parser(vec);
    auto node = parser.parse();
    if (!node.has_value()) {
        std::cerr << "Error: Could not generate AST.\n";
        return EXIT_FAILURE;
    }
    const Node::Exit &parsedNode = node.value();

    // Generating assembly
    CodeGen codeGen(parsedNode);
    std::string assembly = codeGen.generateAsm();
    // std::cout << "Generated assembly:\n" << assembly << '\n';

    // Writing generated assembly to out.asm
    std::ofstream outFile("out.asm");

    // Always check if the file opened successfully
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open output file.\n";
        return EXIT_FAILURE;
    }
    outFile << assembly;
    outFile.close();

    // Check whether writing the assembly succeeded
    if (!outFile) {
        std::cerr << "Error: Failed to write assembly file.\n";
        return EXIT_FAILURE;
    }

    int nasmStatus = std::system("nasm -f elf64 out.asm -o out.o");
    if (nasmStatus != 0) { // Failed to assemble
        std::cerr << "NASM Failed to assemble out.asm\n";
        return EXIT_FAILURE;
    }

    int ldStatus = std::system("ld out.o -o out");
    if (ldStatus != 0) {
        std:: cerr << "Linker failed\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
