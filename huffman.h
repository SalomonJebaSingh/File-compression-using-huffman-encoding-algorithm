#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>
#include <string>
#include <map>
#include <queue>
#include <vector>
#include <fstream>

struct Node {
    char data;
    int freq;
    Node* left;
    Node* right;

    Node(char d, int f) {
        data = d;
        freq = f;
        left = right = nullptr;
    }
};

// Compare by freq first, then by char value for tie-breaking (deterministic)
struct Compare {
    bool operator()(Node* a, Node* b) {
        if (a->freq != b->freq)
            return a->freq > b->freq;
        return (unsigned char)a->data > (unsigned char)b->data;
    }
};

class Huffman {
private:
    Node* root;
    std::map<char, std::string> codeMap;
    std::map<char, int> freqMap;

    void buildFrequencyMap(const std::string& text);
    Node* buildTree();
    void generateCodes(Node* node, std::string code);
    void deleteTree(Node* node);

public:
    Huffman();
    ~Huffman();

    void compress(const std::string& inputFile, const std::string& outputFile);
    void decompress(const std::string& inputFile, const std::string& outputFile);
    void printCodes();
};

#endif
