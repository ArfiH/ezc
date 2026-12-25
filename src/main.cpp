#include <iostream>
#include <fstream>
#include <sstream>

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
    return 0;
}
