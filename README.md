# Huffman Coding Compression Tool

This project is a complete implementation of **Huffman Coding**, a classic lossless data-compression algorithm.  
It allows you to **compress** and **decompress** text files using a custom-built Huffman tree, variable-length encoding, and a binary storage format.

The program reads an input file, compresses or decompresses it, and writes the output to a new file.  
It supports large files, incremental binary I/O, and includes detailed error handling throughout the process.

## 🚀 Features

- Compress any text file into a compact binary format  
- Decompress previously encoded Huffman files  
- Automatically constructs and reconstructs Huffman trees  
- Stores header metadata so encoded files are portable  
- Robust error handling: invalid headers, ASCII validation, corrupted bits  
- Efficient memory usage  
- Full custom implementation (Huffman Tree, bitstrings, header parsing, binary storage)

## 🧪 Build Instructions

Example build command:

```
g++ -std=c++17 -O2 main.cpp Huffman.cpp StorageDriver.cpp -o huffman
```

Run:

```
./huffman
```

## 📘 How to Use

At startup:

```
Would you like to:
1) Compress a file
2) Decompress a file
Enter your choice (1 or 2):
```

### Example (Compression)

```
Enter the path of the file to be compressed: text_files/novel.txt
Enter the path where you'd like the compressed file to be saved: novel.huffman
```

### Example (Decompression)

```
Enter the path of the file to be decompressed: novel.huffman
Enter the path where you'd like the uncompressed file to be saved: novel_decoded.txt
```

## 🧠 Implementation Details

### Compression

1. Read file  
2. Build frequency table  
3. Build Huffman tree  
4. Generate bitstrings  
5. Write header + encoded data  
6. Free memory  

### Decompression

1. Open binary data  
2. Read header  
3. Parse bitstring + codes  
4. Rebuild tree  
5. Decode  
6. Output text  
7. Free memory  

## 🛡️ Error Handling

- Validates header  
- Catches exceptions  
- Skips malformed data  
- Handles bad I/O paths  

## 📊 Compression Results

| File | Original | Compressed | Reduction |
|------|----------|------------|-----------|
| novel.txt | 1.5MB | 850KB | ~45% |
| gogogophers.txt | 120KB | 48KB | ~60% |

## 🧩 Driver Overview

```cpp
#include <iostream>
#include <limits>
#include "Huffman.h"

int main() {
    Huffman* compressor = new Huffman();
    int choice = 0;
    std::string in_file, out_file;

    std::cout << "Would you like to:\n1) Compress a file\n2) Decompress a file\n";

    do {
        std::cout << "Enter your choice (1 or 2): ";
        if (std::cin >> choice) {
            if (choice == 1 || choice == 2) break;
            std::cout << "Invalid choice.\n";
        } else {
            std::cout << "Invalid input.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    } while (true);

    if (choice == 1) {
        std::cout << "Enter the path of the file to be compressed: ";
        std::cin >> in_file;
        std::cout << "Enter the path where you'd like the compressed file to be saved: ";
        std::cin >> out_file;
        compressor->compress(in_file, out_file);
    } else {
        std::cout << "Enter the path of the file to be decompressed: ";
        std::cin >> in_file;
        std::cout << "Enter the path where you'd like the uncompressed file to be saved: ";
        std::cin >> out_file;
        compressor->decompress(in_file, out_file);
    }

    delete compressor;
    return 0;
}
```

## ✍️ Author

Created by **Thao Huynh**  
