#pragma once
#include <string>
#include <vector>

// 1. Tag for identifying the statement type safely
enum class StatementType {
    SELECT,
    INSERT,
    UPDATE,
    DELETE
};

// 2. The Base AST Node
struct ASTNode {
    StatementType type;
    std::string tableName;
    
    virtual ~ASTNode() = default; // Essential for proper cleanup
};

// 3. Concrete Statement Nodes
struct SelectNode : public ASTNode {
    std::vector<std::string> columns; 
    
    // Simplified WHERE clause for the B-Tree lookup (e.g., WHERE id = 5)
    std::string whereColumn;
    std::string whereOperator; 
    std::string whereValue;    

    SelectNode() { type = StatementType::SELECT; }
};

struct InsertNode : public ASTNode {
    std::vector<std::string> columns;
    std::vector<std::string> values;
    
    InsertNode() { type = StatementType::INSERT; }
};

struct UpdateNode : public ASTNode {
    std::string updateColumn;
    std::string updateValue;
    
    // Simplified WHERE clause
    std::string whereColumn;
    std::string whereValue;
    
    UpdateNode() { type = StatementType::UPDATE; }
};

struct DeleteNode : public ASTNode {
    // Simplified WHERE clause
    std::string whereColumn;
    std::string whereValue;
    
    DeleteNode() { type = StatementType::DELETE; }
};