#include <iostream>
#include <limits>
#include "Huffman.h"

int main() {
    // Step 1: Initialize Huffman compressor
    Huffman* compressor = new Huffman();
    int choice = 0;
    std::string in_file, out_file;

    // Step 2: Display menu and get user choice
    std::cout << "Would you like to:" << std::endl
              << "1) Compress a file" << std::endl
              << "2) Decompress a file" << std::endl;

    // Step 3: Prompt for choice until valid input (1 or 2) is received
    do {
        std::cout << "Enter your choice (1 or 2): ";
        if (std::cin >> choice) {
            // Check if choice is valid (1 or 2)
            if (choice == 1 || choice == 2) {
                break; // Valid choice, exit loop
            } else {
                std::cout << "Invalid choice. Please enter 1 or 2." << std::endl;
            }
        } else {
            // Handle non-numeric input
            std::cout << "Invalid input. Please enter a number (1 or 2)." << std::endl;
            std::cin.clear(); // Clear error state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore invalid input
        }
    } while (true);

    // Step 4: Process based on user choice
    if (choice == 1) {
        // Compression
        std::cout << "Enter the path of the file to be compressed: ";
        std::cin >> in_file;
        std::cout << "Enter the path where you'd like the compressed file to be saved: ";
        std::cin >> out_file;
        compressor->compress(in_file, out_file);
    } else {
        // Decompression (choice == 2)
        std::cout << "Enter the path of the file to be decompressed: ";
        std::cin >> in_file;
        std::cout << "Enter the path where you'd like the uncompressed file to be saved: ";
        std::cin >> out_file;
        compressor->decompress(in_file, out_file);
    }

    // Step 5: Clean up dynamically allocated memory
    delete compressor;

    return 0;
}