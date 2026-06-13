# Huffman File Compression Tool

A lossless file compression tool built in C++ using the Huffman Encoding algorithm.

## 📁 Project Structure

```
huffman_compression/
│
├── main.cpp          ← entry point
├── huffman.h         ← class/struct declarations
├── huffman.cpp       ← compression logic
└── README.md         ← this file
```

## 🛠️ How to Compile

Open PowerShell inside the project folder and run:

```
g++ main.cpp huffman.cpp -o huffman
```

## ▶️ How to Run

```
./huffman
```

## 📋 How to Use

1. Create a text file (e.g. `input.txt`) in the same folder
2. Run the program
3. Choose option 1 to compress
4. Enter: input.txt as input, compressed.txt as output
5. Choose option 2 to decompress
6. Enter: compressed.txt as input, output.txt as output
7. Compare input.txt and output.txt — they should be identical ✅

## 🧠 Algorithm Used

- Huffman Encoding (Greedy Algorithm)
- Data Structures: Binary Tree, Min-Heap, Hash Map

## 💡 Example

Input file (input.txt):
```
aaaaabbbcc
```

Huffman codes generated:
```
'a' : 0
'b' : 10
'c' : 11
```

Encoded bits:
```
000001010101011
```
