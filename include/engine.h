#pragma once
#include "ast.h"
#include "btree.h"
#include <vector>
#include <string>

// A simple structure to hold our database records
struct Row {
    int id; // Primary Key
    std::vector<std::string> data;
};

class Engine {
public:
    Engine();
    
    // Main entry point for executing an AST
    void execute(ASTNode* node);

private:
    std::vector<Row> table; // In-memory representation of our data file
    BTree index;            // The B-Tree index for O(log n) lookups
    int nextId;

    // Specific executors
    void executeInsert(InsertNode* node);
    void executeSelect(SelectNode* node);
    // void executeUpdate(UpdateNode* node); // Follows similar pattern
    // void executeDelete(DeleteNode* node); // Follows similar pattern
    
    // File I/O to satisfy the resume requirement
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename);
};