#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/tokenizer.hpp"
#include "../include/code_generator.hpp"

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::RETURN:
            return "RETURN";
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
        return 1;
    }
    std::string filename = argv[1];
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return 1;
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

    // Generating assembly
    CodeGen codeGen(vec);
    std::string assembly = codeGen.generateAsm();
    // std::cout << "Generated assembly:\n" << assembly << '\n';

    // Writing generated assembly to out.asm
    std::ofstream outFile("out.asm");

    // 2. Always check if the file opened successfully
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open output file.\n";
        return 1;
    }
    outFile << assembly;
    outFile.close();

    return 0;
}
