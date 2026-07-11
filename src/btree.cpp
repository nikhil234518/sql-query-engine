#include "../include/btree.h"

BTreeNode::BTreeNode(bool leaf) : isLeaf(leaf) {}

BTree::BTree(int degree) : root(nullptr), t(degree) {}

// Exact Match Lookup (e.g., SELECT * WHERE id = 5)
// Time Complexity: O(log n)
int BTree::search(int key) {
    BTreeNode* curr = root;
    
    while (curr != nullptr) {
        size_t i = 0;
        // Find the first key greater than or equal to k
        while (i < curr->keys.size() && key > curr->keys[i]) {
            i++;
        }
        
        // If the found key is equal to k, return the value (row offset)
        if (i < curr->keys.size() && curr->keys[i] == key) {
            return curr->values[i]; 
        }
        
        // If key is not found and this is a leaf node, it doesn't exist
        if (curr->isLeaf) {
            return -1; 
        }
        
        // Go to the appropriate child
        curr = curr->children[i];
    }
    return -1;
}

// Range Lookup (e.g., SELECT * WHERE id > 10 AND id < 50)
std::vector<int> BTree::rangeQuery(int startKey, int endKey) {
    std::vector<int> result;
    rangeQueryHelper(root, startKey, endKey, result);
    return result;
}

void BTree::rangeQueryHelper(BTreeNode* node, int startKey, int endKey, std::vector<int>& result) {
    if (node == nullptr) return;

    size_t i = 0;
    // Recursively traverse the tree, collecting values within the range
    for (i = 0; i < node->keys.size(); i++) {
        // If the current key is greater than the startKey, we might need to search the left child
        if (!node->isLeaf && node->keys[i] >= startKey) {
            rangeQueryHelper(node->children[i], startKey, endKey, result);
        }
        
        // If the key is within range, add its value to the result
        if (node->keys[i] >= startKey && node->keys[i] <= endKey) {
            result.push_back(node->values[i]);
        }
    }
    
    // Check the last child if the final key is less than or equal to endKey
    if (!node->isLeaf && node->keys[i - 1] <= endKey) {
        rangeQueryHelper(node->children[i], startKey, endKey, result);
    }
}
// --- ADD THIS TO THE BOTTOM OF src/btree.cpp ---

void BTree::insert(int key, int value) {
    if (root == nullptr) {
        root = new BTreeNode(true);
        root->keys.push_back(key);
        root->values.push_back(value);
        return;
    }
    
    // If root is full, tree grows in height
    if (root->keys.size() == (size_t)(2 * t - 1)) {
        BTreeNode* newRoot = new BTreeNode(false);
        newRoot->children.push_back(root);
        splitChild(newRoot, 0, root);
        
        int i = 0;
        if (newRoot->keys[0] < key) i++;
        insertNonFull(newRoot->children[i], key, value);
        
        root = newRoot;
    } else {
        insertNonFull(root, key, value);
    }
}

void BTree::insertNonFull(BTreeNode* node, int key, int value) {
    int i = node->keys.size() - 1;
    
    if (node->isLeaf) {
        // Make room for the new key/value
        node->keys.push_back(0);
        node->values.push_back(0);
        
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1] = node->keys[i];
            node->values[i + 1] = node->values[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->values[i + 1] = value;
    } else {
        while (i >= 0 && node->keys[i] > key) i--;
        
        if (node->children[i + 1]->keys.size() == (size_t)(2 * t - 1)) {
            splitChild(node, i + 1, node->children[i + 1]);
            if (node->keys[i + 1] < key) i++;
        }
        insertNonFull(node->children[i + 1], key, value);
    }
}

void BTree::splitChild(BTreeNode* parent, int i, BTreeNode* fullChild) {
    BTreeNode* newNode = new BTreeNode(fullChild->isLeaf);
    
    // Move the latter half of keys/values to the new node
    for (int j = 0; j < t - 1; j++) {
        newNode->keys.push_back(fullChild->keys[j + t]);
        newNode->values.push_back(fullChild->values[j + t]);
    }
    
    if (!fullChild->isLeaf) {
        for (int j = 0; j < t; j++) {
            newNode->children.push_back(fullChild->children[j + t]);
        }
    }
    
    // Resize the old child
    fullChild->keys.resize(t - 1);
    fullChild->values.resize(t - 1);
    if (!fullChild->isLeaf) fullChild->children.resize(t);
    
    // Insert new child into parent
    parent->children.insert(parent->children.begin() + i + 1, newNode);
    parent->keys.insert(parent->keys.begin() + i, fullChild->keys[t - 1]);
    parent->values.insert(parent->values.begin() + i, fullChild->values[t - 1]);
}