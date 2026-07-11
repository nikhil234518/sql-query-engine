#pragma once
#include <vector>

// 1. The B-Tree Node
struct BTreeNode {
    std::vector<int> keys;     // The indexed column (e.g., Primary ID)
    std::vector<int> values;   // The row index/offset where the data lives
    std::vector<BTreeNode*> children;
    bool isLeaf;

    BTreeNode(bool leaf);
};

// 2. The B-Tree Manager
class BTree {
public:
    BTree(int degree);
    
    // Lookups and Range Queries (Core for the interview)
    int search(int key); 
    std::vector<int> rangeQuery(int startKey, int endKey);
    
    // Insertion
    void insert(int key, int value);

private:
    BTreeNode* root;
    int t; // Minimum degree (defines the range for number of keys)

    // Helper functions for insertion
    void splitChild(BTreeNode* parent, int i, BTreeNode* fullChild);
    void insertNonFull(BTreeNode* node, int key, int value);
    void rangeQueryHelper(BTreeNode* node, int startKey, int endKey, std::vector<int>& result);
};