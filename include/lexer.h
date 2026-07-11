#pragma once
#include <string>
#include <vector>

// Keep the vocabulary small. This is all you need for basic SQL.
enum class TokenType {
    KEYWORD,        // SELECT, INSERT, INTO, VALUES, FROM, WHERE, UPDATE, DELETE, SET
    IDENTIFIER,     // Table names, column names
    SYMBOL,         // =, *, ,, (, )
    NUMBER,         // 123
    STRING_LITERAL, // 'john_doe'
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
public:
    Lexer(const std::string& input);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t position;

    // Helper methods for the state machine
    char peek();
    char advance();
    void skipWhitespace();
    bool isKeyword(const std::string& str);
};