#pragma once
#include "lexer.h"
// Note: Assuming your ASTNode structs from earlier are saved in a file like "ast.h"
#include "ast.h" 
#include <vector>

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    ASTNode* parse(); 

private:
    std::vector<Token> tokens;
    size_t pos;

    // Helper functions for traversing the token stream
    Token current();
    Token consume();
    bool match(TokenType type, const std::string& value = "");

    // Specific parsing paths
    ASTNode* parseSelect();
    ASTNode* parseInsert();
    // parseUpdate() and parseDelete() would follow the same pattern
};