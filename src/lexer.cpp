#include "../include/lexer.h"
#include <cctype>
#include <unordered_set>

Lexer::Lexer(const std::string& input) : source(input), position(0) {}

char Lexer::peek() {
    if (position >= source.length()) return '\0';
    return source[position];
}

char Lexer::advance() {
    if (position >= source.length()) return '\0';
    return source[position++];
}

void Lexer::skipWhitespace() {
    while (std::isspace(peek())) {
        advance();
    }
}

bool Lexer::isKeyword(const std::string& str) {
    static const std::unordered_set<std::string> keywords = {
        "SELECT", "INSERT", "INTO", "VALUES", "FROM", "WHERE", "UPDATE", "DELETE", "SET"
    };
    // In a real scenario, you'd uppercase 'str' before checking. 
    // We assume uppercase SQL commands here for simplicity.
    return keywords.find(str) != keywords.end();
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (position < source.length()) {
        skipWhitespace();
        char current = peek();
        
        if (current == '\0') break;

        // 1. Handle Symbols
        if (current == '=' || current == '*' || current == ',' || current == '(' || current == ')') {
            tokens.push_back({TokenType::SYMBOL, std::string(1, advance())});
            continue;
        }

        // 2. Handle Numbers
        if (std::isdigit(current)) {
            std::string num;
            while (std::isdigit(peek())) {
                num += advance();
            }
            tokens.push_back({TokenType::NUMBER, num});
            continue;
        }

        // 3. Handle Identifiers and Keywords
        if (std::isalpha(current)) {
            std::string text;
            while (std::isalnum(peek()) || peek() == '_') {
                text += advance();
            }
            
            if (isKeyword(text)) {
                tokens.push_back({TokenType::KEYWORD, text});
            } else {
                tokens.push_back({TokenType::IDENTIFIER, text});
            }
            continue;
        }
        
        // Skip unrecognized characters for now to keep it simple
        advance(); 
    }

    tokens.push_back({TokenType::END_OF_FILE, ""});
    return tokens;
}