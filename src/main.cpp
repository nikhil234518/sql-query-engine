#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/engine.h"
#include <iostream>
#include <string>

int main() {
    Engine engine;
    std::string input;

    std::cout << "Welcome to the Custom SQL Engine.\n";
    std::cout << "Type 'EXIT' to quit.\n\n";

    while (true) {
        std::cout << "sql> ";
        std::getline(std::cin, input);

        if (input == "EXIT" || input == "exit") {
            break;
        }
        if (input.empty()) continue;

        // 1. Lexical Analysis
        Lexer lexer(input);
        std::vector<Token> tokens = lexer.tokenize();

        // 2. Parsing
        Parser parser(tokens);
        ASTNode* ast = parser.parse();

        // 3. Execution
        if (ast) {
            engine.execute(ast);
            delete ast; // Clean up the AST after execution
        } else {
            std::cout << "Error: Invalid or unsupported SQL syntax.\n";
        }
    }

    return 0;
}