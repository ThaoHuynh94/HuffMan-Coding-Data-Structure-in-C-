#include "Huffman.h"
#include <unordered_map>
#include <sstream>
#include <string>
#include <fstream>
#include <queue>
#include <map>
#include <algorithm>
#include "Storage/Storage.h"

//ENCODE HELPER FUNCTIONS

std::unordered_map<char, int> Huffman::buildCharacterFrequencyTable(const std::string& inputString) {

    std::unordered_map<char, int> frequencyTable;

    for (char letter : inputString) {
        frequencyTable[letter]++;
    }

    return frequencyTable;
}

Node* Huffman::createHuffmanTree(std::unordered_map<char, int> frequencyTable) {

    std::priority_queue<Node*, std::vector<Node*>, compareWeights> myPriorityQueue;

    for(std::unordered_map<char,int>::const_iterator it = frequencyTable.begin(); it != frequencyTable.end(); it++)
    {
        Node *node = new Node(it->first, it->second);
        myPriorityQueue.push(node);
    }


    while (myPriorityQueue.size() > 1) {
        Node *leftChild = myPriorityQueue.top();
        myPriorityQueue.pop();

        Node *rightChild = myPriorityQueue.top();
        myPriorityQueue.pop();

        //create the internal node from the two smallest nodes and push to Priority Queue
        Node *internalNode = new Node('\0', leftChild->weight + rightChild->weight, leftChild, rightChild);
        myPriorityQueue.push(internalNode);
    }

    //return the root node of Huffman Tree
    return myPriorityQueue.top();
}




std::unordered_map<char, std::string> Huffman::generateBitString(Node* rootNode) {


    std::unordered_map<char, std::string> huffmanMap;
    accessLeafNode(rootNode, "", huffmanMap);

    //Inside the map: A-B0000
    return huffmanMap;
}

void Huffman::accessLeafNode(Node*& currentNode, const std::string& bitstring, std::unordered_map<char, std::string>& huffmanMap) {

    //base case: just for safety purpose

    if (currentNode == nullptr) {
        return;
    }

    //actual base case
    // pre-order: current-> left-> right

    //current
    if (currentNode->letter != '\0') {
        huffmanMap[currentNode->letter] = bitstring;
        return;
    }

    //left
    accessLeafNode(currentNode->zero, bitstring + '0', huffmanMap);

    //right
    accessLeafNode(currentNode->one, bitstring + '1', huffmanMap);
}

std::string Huffman::readFile(const std::string& inputPath) {

    std::ifstream inFile(inputPath, std::ios::binary);

    if (!inFile) {
        std::cerr << "Error opening input file: " << inputPath << std::endl;
        return " ";
    }

    std::string inputString((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());

    if (inputString.empty()) {
        std::cerr << "There is nothing to encode." << std::endl;
        inFile.close();
        return " ";
    }

    inFile.close();
    return inputString;
}

std::string Huffman::generateHeader(const std::string& inputString, const std::unordered_map<char, std::string>& characterAndBitStringMap) {
    std::string myHeader;

    size_t bitstring_length = 0;

    for (char character : inputString) {
        bitstring_length += characterAndBitStringMap.at(character).length();
    }

    myHeader += std::to_string(bitstring_length) + "\n";

    for (std::unordered_map<char, std::string>::const_iterator it = characterAndBitStringMap.begin();
         it != characterAndBitStringMap.end(); ++it)
    {
        //change character into ascii_value
        int ascii_value = static_cast<unsigned char>(it->first);

        //store character and bit string to header file
        myHeader += std::to_string(ascii_value) + ":" + it->second + "|";
    }

    if (!myHeader.empty() && myHeader.back() == '|') {
        myHeader.pop_back();
    }

    myHeader += "\n";

    return myHeader;
}


void Huffman::insertEncodedData(const std::string& inputString, const std::unordered_map<char, std::string>& characterAndBitStringMap, Storage& storage) {

    for (char character : inputString) {
        storage.insert(characterAndBitStringMap.at(character));
    }
}

void Huffman::compress(const std::string& inputPath, const std::string& outputPath) {

    // Step 1: Read the input file
    std::string inputString = readFile(inputPath);
    if (inputString.empty()) return;

    // Step 2: Build the character frequency table, Create the Huffman tree
    Node* rootNode = createHuffmanTree(buildCharacterFrequencyTable(inputString));


    // Step 3: Generate Huffman codes (bitstrings)
    std::unordered_map<char, std::string> characterAndBitStringMap = generateBitString(rootNode);

    // Step 4: Generate the header (bitstring length and code mappings)
    std::string myHeader = generateHeader(inputString, characterAndBitStringMap);

    // Step 5: Open storage for writing
    Storage storage;
    if (!storage.open(outputPath, "write")) {
        std::cerr << "Output File Path cannot be opened!" << std::endl;
        deleteTree(rootNode);
        return;
    }

    // Step 6: Save the header to storage
    storage.setHeader(myHeader);


    // Step 7: Insert encoded data into storage
    insertEncodedData(inputString, characterAndBitStringMap, storage);

    // Step 8: Close storage
    storage.close();

    // Step 9: Free the Huffman tree memory
    deleteTree(rootNode);
}


//DECODE HELPER FUNCTIONS

bool Huffman::openStorageForReading(Storage& storage, const std::string& inputFilePath) {

    if (!storage.open(inputFilePath, "read")) {
        std::cerr << "Error opening input file for reading!" << std::endl;
        return false;
    }

    return true;
}

std::string Huffman::extractBitstring(Storage& storage) {

    std::string encodedText;
    std::string byte;

    while (storage.extract(byte)) {
        encodedText += byte;
    }

    return encodedText;
}

bool Huffman::parseBitstringLength(std::stringstream& headerStream, size_t& bitstring_length) {

    std::string bitStringLength;

    if (!std::getline(headerStream, bitStringLength)) {
        std::cerr << "Error: Failed to read bitstring length!" << std::endl;
        return false;
    }

    std::cout << "Bitstring length: " << bitStringLength << std::endl;

    try {
        bitstring_length = std::stoul(bitStringLength);
        std::cout << "Bitstring length in number form: " << bitstring_length << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error: Invalid bitstring length: " << bitStringLength << std::endl;
        return false;
    }
}

std::unordered_map<std::string, char> Huffman::parseHeader(std::stringstream& headerStream) {

    std::unordered_map<std::string, char> characterAndBitStringMap;

    std::string segment;

    // Read segments from the header stream, delimited by '|'
    while (std::getline(headerStream, segment, '|')) {

        // Check if the segment is empty (e.g., due to consecutive '|' or trailing '|')
        if (segment.empty()) {

            std::cout << "Skipping empty segment" << std::endl;

            // Skip to the next segment
            continue;
        }

        //Debug message
        std::cout << "Parsing segment: " << segment << std::endl;

        // Find the position of the colon separating ASCII value and Huffman code

        size_t positionOfColon = segment.find(':');

        // Validate that the colon exists and is not at the start (ensures proper format)

        if (positionOfColon == std::string::npos || positionOfColon == 0) {

            std::cerr << "Error: Invalid header segment (missing or invalid colon): " << segment << std::endl;

            // Skip to the next segment
            continue;
        }

        // Extract the ASCII value (substring before the colon)
        std::string asciiStringValue = segment.substr(0, positionOfColon);

        // Extract the Huffman code (substring after the colon)
        std::string bitString = segment.substr(positionOfColon + 1);

        // Trim trailing whitespace and null characters from the bitstring
        // Use std::find_if with a lambda to find the last non-whitespace, non-null character
        // Iterate in reverse (rbegin to rend) to locate the first valid character from the end
        bitString.erase(
                std::find_if(bitString.rbegin(), bitString.rend(),
                             [](unsigned char c) { return !std::isspace(c) && c != '\0'; }).base(),
                bitString.end()
        );

        // Check if either the ASCII value or bitstring is empty after trimming
        if (asciiStringValue.empty() || bitString.empty()) {

            std::cerr << "Error: Empty ASCII value or code in segment: " << segment << std::endl;
            continue;
        }

        // Parse and validate the ASCII value and bitstring
        try {
            // Convert the ASCII string to an integer
            int ascii_value = std::stoi(asciiStringValue);

            // Validate that the ASCII value is within the valid range (0-255)

            if (ascii_value < 0 || ascii_value > 255) {
                // out-of-range ASCII value
                std::cerr << "Error: Invalid ASCII value (" << ascii_value << ") in segment: " << segment << std::endl;

                continue;
            }

            // Validate that the bitstring contains only '0' and '1' characters
            // Use std::all_of with a lambda to check each character in the bitstring
            if (!std::all_of(bitString.begin(), bitString.end(),
                             [](char c) { return c == '0' || c == '1'; })) {

                // Print error message for invalid characters in the bitstring
                std::cerr << "Error: Invalid characters in bit string: " << bitString
                          << " (segment: " << segment << ")" << std::endl;

                // Skip to the next segment
                continue;
            }

            // Convert the valid ASCII value back to a char
            char character = static_cast<char>(ascii_value);

            // Store the bitstring-to-character mapping in the unordered_map
            characterAndBitStringMap[bitString] = character;

        } catch (const std::exception& e){
            // Catch any conversion errors (e.g., non-numeric ASCII value)
            // Print error message with the exception details

            std::cerr << "Error: Invalid ASCII value format in segment: " << segment
                      << " (" << e.what() << ")" << std::endl;
            // Skip to the next segment
            continue;
        }
    }

    return characterAndBitStringMap;
}

void Huffman::writeFile(const std::string& filePath, const std::string& text) {

    std::ofstream outFile(filePath);

    if (!outFile.is_open()) {
        std::cerr << "Error opening file for writing: " << filePath << std::endl;
        return;
    }

    outFile << text;
    outFile.close();
}

void Huffman::deleteTree(Node* currentNode) {

    if (currentNode) {
        deleteTree(currentNode->zero);

        deleteTree(currentNode->one);

        delete currentNode;
    }
}

std::string Huffman::readHeader(Storage& storage) {

    std::string myEncodedHeader = storage.getHeader();

    if (myEncodedHeader.empty()) {
        std::cerr << "Error: Empty header!" << std::endl;
        storage.close();
        return "";
    }

    return myEncodedHeader;
}

Node* Huffman::rebuildTree(const std::unordered_map<std::string, char>& characterAndBitStringMap) {
    Node* root = new Node('\0', 0);

    for (std::unordered_map<std::string, char>::const_iterator it = characterAndBitStringMap.begin();
         it != characterAndBitStringMap.end(); ++it) {
        Node* currentNode = root;
        std::string bitString = it->first;
        char character = it->second;

        for (char bit : bitString) {

            if (bit == '0') {

                //create a new node on the left

                if (currentNode->zero == nullptr) {
                    currentNode->zero = new Node('\0', 0);
                }

                currentNode = currentNode->zero;

            } else if (bit == '1') {

                //create a new node on the right

                if (currentNode->one == nullptr) {
                    currentNode->one = new Node('\0', 0);
                }

                currentNode = currentNode->one;
            }

        }
        currentNode->letter = character;
    }
    return root;
}

std::string Huffman::decodeText(Node* root, const std::string& encodedText, size_t bitstringLength) {

    std::string decodedText;

    Node* currentNode = root;

    for (size_t i = 0; i < bitstringLength; ++i) {
        char bit = encodedText[i];

        if (bit == '0') {
            currentNode = currentNode->zero;

        } else if (bit == '1') {
            currentNode = currentNode->one;
        } else {
            std::cerr << "Warning: Ignoring invalid bit '" << bit << "' in encoded text" << std::endl;
            continue;
        }

        //checking if the currentNode is a leaf node

        if (currentNode && (!currentNode->zero) && (!currentNode->one)) {
            decodedText += currentNode->letter;
            currentNode = root;
        }
    }
    return decodedText;
}

void Huffman::decompress(const std::string& inputFilePath, const std::string& outputFilePath) {

    // Step 1: Open storage for reading
    Storage storage;

    if (!openStorageForReading(storage, inputFilePath)) {
        return;
    }

    // Step 2: Read the header
    std::string myEncodedHeader = readHeader(storage);

    if (myEncodedHeader.empty()) {
        return;
    }

    std::cout << "Raw header content: " << myEncodedHeader << std::endl;

    // Step 3: Parse the bitstring length from the header
    std::stringstream headerStream(myEncodedHeader);

    size_t bitstring_length;
    if (!parseBitstringLength(headerStream, bitstring_length)) {
        storage.close();
        return;
    }

    // Step 4: Parse the header to get code-to-character mappings
    std::unordered_map<std::string, char> characterAndBitStringMap = parseHeader(headerStream);

    if (characterAndBitStringMap.empty()) {
        std::cerr << "Error: No valid segments found in header!" << std::endl;
        storage.close();
        return;
    }

    // Step 5: Rebuild the Huffman tree
    Node* root = rebuildTree(characterAndBitStringMap);

    // Step 6: Extract the encoded bitstring
    std::string encodedText = extractBitstring(storage);

    // Step 7: Decode the bitstring to text
    std::string decodedText = decodeText(root, encodedText, bitstring_length);

    // Step 8: Write the decoded text to a file
    writeFile(outputFilePath, decodedText);

    // Step 9: Close storage
    storage.close();

    // Step 10: Free the Huffman tree memory
    deleteTree(root);
}