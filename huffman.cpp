#include "huffman.h"
#include <stdexcept>
#include <sstream>

Huffman::Huffman() { root = nullptr; }

Huffman::~Huffman() { deleteTree(root); }

void Huffman::deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void Huffman::buildFrequencyMap(const std::string& text) {
    freqMap.clear();
    for (char c : text) freqMap[c]++;
}

Node* Huffman::buildTree() {
    std::priority_queue<Node*, std::vector<Node*>, Compare> minHeap;
    // std::map iterates in sorted key order → always same insertion order
    for (auto& pair : freqMap)
        minHeap.push(new Node(pair.first, pair.second));

    while (minHeap.size() > 1) {
        Node* left  = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left  = left;
        merged->right = right;
        minHeap.push(merged);
    }
    return minHeap.top();
}

void Huffman::generateCodes(Node* node, std::string code) {
    if (!node) return;
    if (!node->left && !node->right) {
        codeMap[node->data] = code;
        return;
    }
    generateCodes(node->left,  code + "0");
    generateCodes(node->right, code + "1");
}

void Huffman::printCodes() {
    std::cout << "\n--- Huffman Codes ---\n";
    for (auto& pair : codeMap)
        std::cout << "  ASCII(" << (int)(unsigned char)pair.first
                  << ") '" << pair.first << "' : " << pair.second << "\n";
    std::cout << "---------------------\n";
}

void Huffman::compress(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open())
        throw std::runtime_error("Cannot open input file: " + inputFile);

    std::string text((std::istreambuf_iterator<char>(inFile)),
                      std::istreambuf_iterator<char>());
    inFile.close();

    if (text.empty())
        throw std::runtime_error("Input file is empty.");

    buildFrequencyMap(text);
    root = buildTree();
    codeMap.clear();
    generateCodes(root, "");

    std::string encodedBits = "";
    for (char c : text)
        encodedBits += codeMap[c];

    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open())
        throw std::runtime_error("Cannot open output file: " + outputFile);

    outFile << freqMap.size() << "\n";
    for (auto& pair : freqMap)
        outFile << (int)(unsigned char)pair.first << " " << pair.second << "\n";
    outFile << encodedBits.size() << "\n";
    outFile << encodedBits;
    outFile.close();

    std::cout << "\nCompression complete!\n";
    std::cout << "   Original size  : " << text.size() << " bytes\n";
    std::cout << "   Encoded bits   : " << encodedBits.size() << " bits\n";
    std::cout << "   Output file    : " << outputFile << "\n";
    printCodes();
}

void Huffman::decompress(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open())
        throw std::runtime_error("Cannot open input file: " + inputFile);

    std::string line;

    // Read map size
    std::getline(inFile, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    int mapSize = std::stoi(line);

    // Read freq map
    freqMap.clear();
    for (int i = 0; i < mapSize; i++) {
        std::getline(inFile, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::istringstream ss(line);
        int asciiVal, freq;
        ss >> asciiVal >> freq;
        freqMap[(char)(unsigned char)asciiVal] = freq;
    }

    // Read total bits
    std::getline(inFile, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    int totalBits = std::stoi(line);

    // Read encoded bits
    std::string encodedBits;
    std::getline(inFile, encodedBits);
    if (!encodedBits.empty() && encodedBits.back() == '\r') encodedBits.pop_back();
    inFile.close();

    // Rebuild tree — same freqMap → same tree (deterministic now)
    deleteTree(root);
    root = buildTree();

    // Decode
    std::string decodedText = "";
    Node* current = root;
    int bitsRead = 0;

    for (char bit : encodedBits) {
        if (bitsRead >= totalBits) break;
        if (bit == '0') current = current->left;
        else            current = current->right;
        bitsRead++;

        if (!current->left && !current->right) {
            decodedText += current->data;
            current = root;
        }
    }

    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open())
        throw std::runtime_error("Cannot open output file: " + outputFile);
    outFile << decodedText;
    outFile.close();

    std::cout << "\nDecompression complete!\n";
    std::cout << "   Decoded characters: " << decodedText.size() << "\n";
    std::cout << "   Output file       : " << outputFile << "\n";
}
