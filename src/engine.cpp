#include "../include/engine.h"
#include <iostream>
#include <fstream>
#include <sstream>

Engine::Engine() : index(3), nextId(1) {
    // On startup, we would load existing data from disk
    // loadFromFile("data/database.csv");
}

void Engine::execute(ASTNode* node) {
    if (!node) return;
    
    // Route to the correct execution function based on the AST Node type
    switch (node->type) {
        case StatementType::INSERT:
            executeInsert(static_cast<InsertNode*>(node));
            break;
        case StatementType::SELECT:
            executeSelect(static_cast<SelectNode*>(node));
            break;
        case StatementType::UPDATE:
            // Implementation for UPDATE
            break;
        case StatementType::DELETE:
            // Implementation for DELETE
            break;
    }
}

void Engine::executeInsert(InsertNode* node) {
    Row newRow;
    newRow.id = nextId++;
    newRow.data = node->values;
    
    // 1. Store the row in our main table
    table.push_back(newRow);
    int rowOffset = table.size() - 1; // The physical "location" of the data

    // 2. Update the B-Tree index with the primary key and the physical location
    index.insert(newRow.id, rowOffset);
    
    std::cout << "Query OK, 1 row affected. (ID: " << newRow.id << ")\n";
    
    // 3. Persist to disk
    // saveToFile("data/database.csv");
}

void Engine::executeSelect(SelectNode* node) {
    // Fast path: If there is a WHERE clause on the indexed primary key
    if (node->whereColumn == "id" && node->whereOperator == "=") {
        int searchId = std::stoi(node->whereValue);
        
        // O(log n) lookup using the B-Tree
        int rowOffset = index.search(searchId);
        
        if (rowOffset != -1) {
            std::cout << "Found Row -> ID: " << table[rowOffset].id << " | Data: ";
            for (const auto& val : table[rowOffset].data) {
                std::cout << val << " ";
            }
            std::cout << "\n";
        } else {
            std::cout << "Empty set (0 rows).\n";
        }
    } else {
        // Slow path: Full table scan (O(n)) if the query doesn't hit our index
        std::cout << "Executing full table scan...\n";
        // Logic to iterate through 'table' and check conditions would go here
    }
}

// Basic File I/O to demonstrate persistence
void Engine::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    for (const auto& row : table) {
        file << row.id;
        for (const auto& val : row.data) {
            file << "," << val;
        }
        file << "\n";
    }
}