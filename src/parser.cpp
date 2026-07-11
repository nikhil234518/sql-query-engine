#include "../include/parser.h"

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

Token Parser::current() {
    if (pos < tokens.size()) return tokens[pos];
    return {TokenType::END_OF_FILE, ""};
}

Token Parser::consume() {
    Token tok = current();
    pos++;
    return tok;
}

bool Parser::match(TokenType type, const std::string& val) {
    if (current().type == type && (val.empty() || current().value == val)) {
        consume();
        return true;
    }
    return false;
}

// The main entry point routes to the correct function based on the first keyword
ASTNode* Parser::parse() {
    if (match(TokenType::KEYWORD, "SELECT")) return parseSelect();
    if (match(TokenType::KEYWORD, "INSERT")) return parseInsert();
    
    return nullptr; // Return null if it's an unsupported command
}

ASTNode* Parser::parseSelect() {
    SelectNode* node = new SelectNode();

    // 1. Parse Columns (e.g., SELECT id, name)
    while (current().type == TokenType::IDENTIFIER || current().value == "*") {
        node->columns.push_back(consume().value);
        if (!match(TokenType::SYMBOL, ",")) break; // Stop if no comma follows
    }

    // 2. Parse FROM table_name
    if (match(TokenType::KEYWORD, "FROM")) {
        if (current().type == TokenType::IDENTIFIER) {
            node->tableName = consume().value;
        }
    }

    // 3. Parse WHERE clause (e.g., WHERE id = 5)
    if (match(TokenType::KEYWORD, "WHERE")) {
        if (current().type == TokenType::IDENTIFIER) {
            node->whereColumn = consume().value;
            node->whereOperator = consume().value; // Consumes '=', '>', etc.
            node->whereValue = consume().value;
        }
    }

    return node;
}

ASTNode* Parser::parseInsert() {
    InsertNode* node = new InsertNode();

    // 1. Parse INTO table_name
    match(TokenType::KEYWORD, "INTO");
    if (current().type == TokenType::IDENTIFIER) {
        node->tableName = consume().value;
    }

    // 2. Parse VALUES (val1, val2)
    if (match(TokenType::KEYWORD, "VALUES")) {
        match(TokenType::SYMBOL, "(");
        
        while (current().type != TokenType::SYMBOL || current().value != ")") {
            if (current().type != TokenType::SYMBOL || current().value != ",") {
                node->values.push_back(consume().value);
            } else {
                consume(); // Skip commas between values
            }
        }
        match(TokenType::SYMBOL, ")");
    }

    return node;
}