/*
Name: Diego Juan Garcia-Mayoral Pena
Unumber: U92420315
Description:
    This is the header file for the HuffmanTree. This file contains all of the methods that will be needed to succesfuly run the HuffmanTree
    program. All of the declared virtual functions below are then defined in the base file "HuffmanTree.cpp".
*/


#ifndef HUFFMANTREE_H
#define HUFFMANTREE_H

#include <iostream>
#include <string>
#include <map>
#include "HuffmanBase.hpp"
#include "HeapQueue.hpp"
using namespace std;


class HuffmanTree {

    public:
    // Constructor and Destructor
    HuffmanTree();
    ~HuffmanTree();


    // Required abstract methods for the program
    virtual string compress(const string inputStr);
    virtual string serializeTree() const;
    virtual void serializeTreeHelper(HuffmanNode* curr, string& ans_str) const;
    virtual string decompress(const string inputCode, const string serializedTree);
    virtual void map_frequency_creation(const string inputStr, map<char, int>& compress_map);
    virtual HuffmanNode* deserializeTree(const string& serialized_tree ) const;
     


    private:
    // Root of the tree
    HuffmanNode* root = nullptr;

    // Helper method to destroy the tree
    void destroyTree(HuffmanNode* node);

    // Helper function to generate all codes recursively
    void generateCodes(HuffmanNode* curr, string code, map<char, string>& codes);


};


#endif