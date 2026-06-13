#include <iostream>
#include <string>
#include "huffman.h"

void showMenu() {
    std::cout << "\n====================================\n";
    std::cout << "   Huffman File Compression Tool\n";
    std::cout << "====================================\n";
    std::cout << "  1. Compress a file\n";
    std::cout << "  2. Decompress a file\n";
    std::cout << "  3. Exit\n";
    std::cout << "====================================\n";
    std::cout << "Enter choice: ";
}

int main() {
    Huffman huffman;
    int choice;
    std::string inputFile, outputFile;

    std::cout << "\nWelcome to Huffman Compression Tool!\n";

    while (true) {
        showMenu();
        std::cin >> choice;

        switch (choice) {

            case 1:
                std::cout << "\nEnter input file name  : ";
                std::cin >> inputFile;
                std::cout << "Enter output file name : ";
                std::cin >> outputFile;
                try {
                    huffman.compress(inputFile, outputFile);
                } catch (std::exception& e) {
                    std::cout << "\nError: " << e.what() << "\n";
                }
                break;

            case 2:
                std::cout << "\nEnter compressed file name : ";
                std::cin >> inputFile;
                std::cout << "Enter output file name     : ";
                std::cin >> outputFile;
                try {
                    huffman.decompress(inputFile, outputFile);
                } catch (std::exception& e) {
                    std::cout << "\nError: " << e.what() << "\n";
                }
                break;

            case 3:
                std::cout << "\nGoodbye!\n\n";
                return 0;

            default:
                std::cout << "\nInvalid choice. Try again.\n";
        }
    }

    return 0;
}