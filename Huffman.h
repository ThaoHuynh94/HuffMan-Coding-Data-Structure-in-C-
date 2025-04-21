#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <map>
#include <unordered_map>
#include <queue>
#include <vector>
#include <string>
#include <queue>
#include <fstream>
#include "Node.h"
#include "Storage/Storage.h"
#include <unordered_map>
#include <map>

// Forward declaration
class Node;
class Storage;

/**
 * @class Huffman
 * @brief Implements Huffman coding for lossless text file compression and decompression.
 *
 * This class provides methods to compress text files into a binary format using Huffman coding
 * and decompress them back to the original text. It builds a Huffman tree based on character
 * frequencies, generates variable-length codes, and stores them with a header for decoding.
 * Private helper functions handle tree construction, code generation, open and close file, and decoding.
 */
class Huffman {
private:
    // ENCODING HELPER FUNCTIONS
    /**
     * @brief Reads the content of a file into a string in binary mode.
     * @param inputPath Path to the input text file.
     * @return The file content as a string, or a single space (" ") if the file cannot be opened or is empty.
     * @note Uses std::ifstream in binary mode to handle all character types accurately.
     */
    std::string readFile(const std::string& inputPath);

    /**
     * @brief Constructs a frequency table for characters in the input string.
     * @param inputString The input text to analyze.
     * @return An unordered_map mapping each character to its frequency (number of occurrences).
     * @note Iterates through the string, incrementing counts in an unordered_map for efficiency.
     */
    std::unordered_map<char, int> buildCharacterFrequencyTable(const std::string& inputString);

    /**
     * @brief Builds a Huffman tree from a character frequency table.
     * @param frequencyTable Map of characters to their frequencies.
     * @return Pointer to the root node of the Huffman tree.
     * @note Uses a priority queue with a custom comparator (compareWeights) to merge lowest-frequency nodes, ensuring optimal code lengths.
     */
    Node* createHuffmanTree(std::unordered_map<char, int> frequencyTable);

    /**
     * @brief Generates Huffman codes for each character by traversing the Huffman tree.
     * @param rootNode Pointer to the root node of the Huffman tree.
     * @return An unordered_map mapping each character to its Huffman code (binary string, e.g., "01").
     * @note Calls accessLeafNode recursively to build codes (0 for left, 1 for right).
     */
    std::unordered_map<char, std::string> generateBitString(Node* rootNode);

    /**
     * @brief Recursively traverses the Huffman tree to assign codes to leaf nodes.
     * @param currentNode Pointer to the current node in the tree.
     * @param bitstring The current binary code being built (e.g., "01").
     * @param huffmanMap Map to store character-to-code mappings.
     * @note Appends '0' for left child, '1' for right child; stores code when a leaf (character) is reached.
     */
    void accessLeafNode(Node*& currentNode, const std::string& bitstring, std::unordered_map<char, std::string>& huffmanMap);

    /**
     * @brief Creates a header for the compressed file containing bitstring length and code mappings.
     * @param inputString The original input text.
     * @param characterAndBitStringMap Map of characters to their Huffman codes.
     * @return A string with format: "<bitstring_length>\n<ascii1>:<code1>|<ascii2>:<code2>|...\n".
     * @note Uses a range-based for loop to iterate over the map; converts characters to ASCII values for storage.
     * @example For "gogopher", might return "49\n103:0|111:10|112:110|...\n".
     */
    std::string generateHeader(const std::string& inputString, const std::unordered_map<char, std::string>& characterAndBitStringMap);

    /**
     * @brief Writes the encoded bitstring to the storage object.
     * @param inputString The original input text.
     * @param characterAndBitStringMap Map of characters to their Huffman codes.
     * @param storage Storage object for writing to the output file.
     * @note Converts each character to its Huffman code and inserts it into storage.
     */
    void insertEncodedData(const std::string& inputString, const std::unordered_map<char, std::string>& characterAndBitStringMap, Storage& storage);

    // DECODING HELPER FUNCTIONS
    /**
     * @brief Opens the storage object for reading a compressed file.
     * @param storage The storage object to configure.
     * @param inputFilePath Path to the compressed binary file.
     * @return True if the file is opened successfully, false otherwise.
     * @note Calls Storage::open with "read" mode; prints error if opening fails.
     */
    bool openStorageForReading(Storage& storage, const std::string& inputFilePath);

    /**
     * @brief Retrieves the header from the compressed file via the storage object.
     * @param storage The storage object containing the compressed file.
     * @return The header string, or empty if the header is missing or invalid.
     * @note Closes storage and prints an error if the header is empty.
     */
    std::string readHeader(Storage& storage);

    /**
     * @brief Parses the bitstring length from the header stream.
     * @param headerStream Stringstream containing the header.
     * @param bitstring_length Output parameter for the parsed bitstring length.
     * @return True if parsed successfully, false if the length is invalid or missing.
     * @note Uses std::stoul to convert the first line to a number; handles conversion errors.
     */
    bool parseBitstringLength(std::stringstream& headerStream, size_t& bitstring_length);

    /**
     * @brief Parses the header to extract Huffman code-to-character mappings.
     * @param headerStream Stringstream containing the header.
     * @return An unordered_map mapping Huffman codes (e.g., "01") to characters.
     * @note Splits header by '|', parses "ascii:code" segments; uses lambdas with std::find_if and std::all_of for validation.
     * @example For "103:0|111:10", returns { "0": 'g', "10": 'o' }.
     */
    std::unordered_map<std::string, char> parseHeader(std::stringstream& headerStream);

    /**
     * @brief Reconstructs the Huffman tree from code-to-character mappings.
     * @param characterAndBitStringMap Map of Huffman codes to characters.
     * @return Pointer to the root node of the rebuilt Huffman tree.
     * @note Creates nodes for each code path, assigning characters to leaf nodes.
     */
    Node* rebuildTree(const std::unordered_map<std::string, char>& characterAndBitStringMap);

    /**
     * @brief Extracts the encoded bitstring from the storage object.
     * @param storage The storage object containing the compressed data.
     * @return The concatenated bitstring (e.g., "0100110").
     * @note Reads bytes from storage and combines them into a single string.
     */
    std::string extractBitstring(Storage& storage);

    /**
     * @brief Decodes the bitstring back to text using the Huffman tree.
     * @param root Pointer to the root node of the Huffman tree.
     * @param encodedText The encoded bitstring.
     * @param bitstringLength The number of valid bits to process.
     * @return The decoded text string.
     * @note Traverses the tree (0 for left, 1 for right), collecting characters at leaf nodes; ignores invalid bits.
     */
    std::string decodeText(Node* root, const std::string& encodedText, size_t bitstringLength);

    /**
     * @brief Writes a string to an output file.
     * @param filePath Path to the output text file.
     * @param text The string to write.
     * @note Uses std::ofstream; prints an error if the file cannot be opened.
     */
    void writeFile(const std::string& filePath, const std::string& text);

    /**
     * @brief Recursively deletes the Huffman tree to free memory.
     * @param currentNode Pointer to the current node to delete.
     * @note Performs a post-order traversal to delete child nodes before the parent.
     */
    void deleteTree(Node* currentNode);

public:
    /**
     * @brief Compresses a text file into a binary file using Huffman coding.
     * @param inputPath Path to the input text file.
     * @param outputPath Path to save the compressed binary file.
     * @note Reads the file, builds a Huffman tree, generates codes, writes header and encoded data, and cleans up memory.
     * @note Exits early if the input file is empty or cannot be opened.
     */
    void compress(const std::string& inputPath, const std::string& outputPath);

    /**
     * @brief Decompresses a binary file back to a text file.
     * @param inputFilePath Path to the compressed binary file.
     * @param outputFilePath Path to save the decompressed text file.
     * @note Reads the header, rebuilds the Huffman tree, decodes the bitstring, writes the output, and cleans up memory.
     * @note Exits early if the file cannot be opened or the header is invalid.
     */
    void decompress(const std::string& inputFilePath, const std::string& outputFilePath);
};

#endif // HUFFMAN_H