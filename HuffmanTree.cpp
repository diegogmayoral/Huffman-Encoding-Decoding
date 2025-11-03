/*
Name: Diego Juan Garcia-Mayoral Pena
Unumber: U92420315
Description: 
    This file contains all of the definitions of all the declared methods of the "HuffmanTree.hpp" file. Along the way, while the 
    program was being implemented, several helper methods were needed to perform the neccesary goals of the Assignment (specially
    when performing recursion).
*/

#include <iostream>
#include <vector>
#include <stack>
#include <map>
#include "HuffmanTree.hpp"
using namespace std;


// Constructor Definition:
HuffmanTree::HuffmanTree() {};

// Destructor Definition:
HuffmanTree::~HuffmanTree() {

    // Call helper function to destroy the nodes of the tree recursively
    destroyTree(root);

};


// Function that creates the map with the frequencies of each letter
void HuffmanTree::map_frequency_creation(const string inputStr, map<char, int>& my_map) {

    // For loop that iterates through all the string input
    for (char val : inputStr) {

        // Increment if key already exists and create a new key assigned to 1 in case it doesn't
        my_map[val]++;

    }

};


// Function that encodes each character in the tree recursively
void HuffmanTree::generateCodes(HuffmanNode* curr, string code, map<char, string>& code_map) {

    // base case
    if (!curr) return;

    // If the node has no children (A 1 only node tree (there is only a root))
    if (!curr->left && !curr->right) {

        code_map[curr->getCharacter()] = code;

        return;

    }

    // Go Left: add '0' to the code string
    if (curr->left) {

        generateCodes(curr->left, code + "0", code_map);

    }

    // Go Right: add '1' to the code string
    if (curr->right) {

        generateCodes(curr->right, code + "1", code_map);

    }


};


// Function that compresses the input string into the code string
string HuffmanTree::compress(const string inputStr) {

    // Define the neccesary variables/objects
    map<char, int> function_map;
    HeapQueue<HuffmanNode*, HuffmanNode::Compare> My_heap; // -> Use "HuffmanNode" as Element, and "compare" as comparator
    string ans_str = "";


    // Condition for empty str
    if (inputStr.empty()) {

        return "";

    }


    // Step 1: Create a map that contains all the key,value pairs for the words in the string based on their frequency
    map_frequency_creation(inputStr, function_map);


    // Step 1.5: Handle single character case
    if (function_map.size() == 1) {

        HuffmanNode* new_node = new HuffmanNode(function_map.begin()->first, function_map.begin()->second, nullptr, nullptr, nullptr);
        My_heap.insert(new_node);

    }


    // Step 2: Based on the key,value pairs in the hash, create Nodes that contains their information and add them to the
    //         Heap-based priority queue
    for (auto pair : function_map ) {

        HuffmanNode* new_node = new HuffmanNode(pair.first, pair.second, nullptr, nullptr, nullptr);

        My_heap.insert(new_node);

    }


    // Step 3: Iterate through the heap and create new trees
    //         and re-insert them in the Heap as new nodes
    while (My_heap.size() > 1) {

        // Remove first minimum element of the Queue
        HuffmanNode* left_child = My_heap.min();
        My_heap.removeMin();

        // Remove second minimum element of the Queue
        HuffmanNode* right_child = My_heap.min();
        My_heap.removeMin();

        // Create new parent node
        HuffmanNode* parent_node = new HuffmanNode('\0', right_child->getFrequency() + left_child->getFrequency(), nullptr, left_child, right_child);

        // Add new tree to the Heap
        My_heap.insert(parent_node);

    }

    // Step 3: Delete the Heap and make the last node of the heap the root of the tree
    this->root = My_heap.min();
    My_heap.removeMin();

    // Step 4: Create an iterator to be able to iterate through the tree
    HuffmanNode* iterator = root;

    // Step 5: Once the Heap is one full tree, create a Map
    //         that stores the binary codes for each character
    map<char, string> final_codes;
    generateCodes(iterator, "", final_codes);


    // Step 6: Add all of the encoded strings into the same string
    //         as the answer of the problem
    for (char val : inputStr) {

        ans_str += final_codes.at(val);

    }

    return ans_str;

};


// SerializeTree using post order traversal
string HuffmanTree::serializeTree() const {

    if (!this->root) { // -> Check the stored root

        return "";

    }

    // Initialize the returning string to an empty string to be able to add future chars to the string
    string serialized_result = "";

    // Call the recursive helper function
    serializeTreeHelper(root, serialized_result);

    return serialized_result;

};


// Helper recursive function for the tree serialization
void HuffmanTree::serializeTreeHelper(HuffmanNode* curr, string& ans_str) const {

    // Base case
    if (!curr) return;
    
    // Post-order: left, right, then current node
    serializeTreeHelper(curr->left, ans_str);
    serializeTreeHelper(curr->right, ans_str);
    
    if (curr->isLeaf()) {

        ans_str += 'L';
        ans_str += curr->getCharacter();

    } else if (curr->isBranch()) {

        ans_str += 'B';

    }

};


// Function that decompresses the tree based on the serialization
string HuffmanTree::decompress(const string inputCode, const string serializedTree) {

    // Initialize ans_str to an empty str
    string ans_str = "";

    // Step 1: Deserialize the tree by calling the helper function
    HuffmanNode* my_tree = deserializeTree(serializedTree);

    // Step 1.5: Create an iterator to be able to traverse the tree multiple times to be able to decode the tree
    HuffmanNode* iterator = my_tree;

    // Step 2: Based on the input characters from the inputCode, traverse the tree and find the chars
    for (size_t j = 0; j <= inputCode.length(); j++) {

        if (inputCode[j] == '0') iterator = iterator->left;
        if (inputCode[j] == '1') iterator = iterator->right;

        if (iterator->isLeaf()) {

            ans_str += iterator->getCharacter();
            iterator = my_tree;

        }

    }

    return ans_str;

};


// Helper Function for decompression
HuffmanNode* HuffmanTree::deserializeTree(const string& serializedTree) const {

    // If there is no serializedTree return nullptr
    if (serializedTree.empty()) return nullptr;
    
    // Declare a stack that will 
    stack<HuffmanNode*> nodeStack;
    
    for (size_t i = 0; i < serializedTree.length(); i++) {

        if (serializedTree[i] == 'L') {

            // NCheck if the serializeTree is properly formatted (if there is an 'L' but no character next, then the serializedTree format is incorrect)
            if (i + 1 >= serializedTree.length()) return nullptr;

            // Assign the character that is next to the 'L' to 'c'
            char c = serializedTree[++i];

            // Push the character into the stack
            nodeStack.push(new HuffmanNode(c, 0));

        } else if (serializedTree[i] == 'B') {

            // Check if the stack contains only one element
            if (nodeStack.size() < 2) return nullptr;
            
            // top element in the stack is the right node, and the next is the left node
            HuffmanNode* right = nodeStack.top(); nodeStack.pop();
            HuffmanNode* left = nodeStack.top(); nodeStack.pop();
            
            // Create a new node based on the right and left nodes previously taken out of the stack
            HuffmanNode* branch = new HuffmanNode('\0', 0, nullptr, left, right);

            // Add the new subtree to the stack
            nodeStack.push(branch);
        }
    }

    // If stack contains only one element, return it
    return (nodeStack.size() == 1) ? nodeStack.top() : nullptr;

};



// Recursive helper function for memory cleanup (Post-Order traversal for safe deletion)
void HuffmanTree::destroyTree(HuffmanNode* node) {

    // 1. Base Case: If the pointer is null, stop the recursion
    if (node) {

        // Recurse Left: Go as far down the left branch as possible
        destroyTree(node->left);

        // Recurse Right: Go as far down the right branch as possible
        destroyTree(node->right);

        // Process Node (Delete): Only delete the current node after both its left and right children have been fully processed and deleted

        delete node;

    }

}