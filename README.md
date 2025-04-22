# Huffman Coding Lab

For this lab assignment you are going to create a text file compression program.  To accomplish this use the Huffman tree as described in the Huffman Coding Handout by Owen L. Astrachan and Chapter 30.1 of your text.  

Your program should ask the user if they wish to encode or decode a file, then prompt the user for the file path of the file to open, then prompt the user for a filename to save the new file under.  It should then open the file encode or decode the content and save it to the new file path entered.  

If you code your program well you should be able to compress the larger text file examples to almost half their original size. 

## Developing and testing:
This time there are no automated tests for you to use or any starting code, it's all up to you.  I might recommend starting with a Huffman ADT class with encode and decode interface methods, but it's up to you. You can and should use STD Container libraries for Hash Tables, Unordered Lists, Priority Queues if you need them, but you ***must code the Huffman tree yourself***. I've included a few example files you can use to test your program.  

Below in this ReadMe file add a short description of how to use your program and how it is implemented.  Include some results from your compression tests, how much are you able to compress a large text file? 

## Your program needs to:

1. Ask the user if they want to compress of decompress a file.  
2. Get input file path.
3. Get a path to save the new compressed or decompressed file.
4. And then exit.  Your program should **not** remain open between compression and decompression sessions. 

### Example of running the program to compress a file:

![Compress Example](images/compressing.png)

### Example of running the program to decompress a file:

![Decompress Example](images/decompressing.png)


## Writing to a binary file. 
One of the things this assignment requires is that you be able to write a binary string as a binary file.  Since this is outside the scope of this class I've included a Storage Class for you to use or emulate.  The Storage driver will take Binary string chunks and store them to a binary file.  It will also open a binary file and return to you binary string chunks 8 bits at a time. It will also allow you to store and read header information that you'll need to stash and rebuild your huffman tree. See the StorageDriver.cpp for an example of how to use the Storage Class. 

## Huffman Node and using a priority queue
I've also included a Node.h file that can be used for the huffman tree or as an example.  When putting Node pointers in a stl priority queue you'll need to let the queue know how to compare two nodes.  The struct compareWeights in the Node.h file does exactly this.  You can find more information here: https://www.geeksforgeeks.org/stl-priority-queue-for-structure-or-class/

**Grading rubric 200 points for the first lab assignment**

| Points | Requirements                                                                                                                                                                                                                                                            |
|--------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 30     | Huffman Tree: You code demonstrates the ability to create a Huffman tree.                                                                                                                                                                                               |
| 30     | Encoding:  Your program is able to encode a string using the Huffman tree.                                                                                                                                                                                              |       
| 30     | Decoding: Your program is able to decode a string using the Huffman tree.                                                                                                                                                                                               |  
| 30     | Efficiency: Your code should take no more than a few seconds to compress or decompress the example files given. |                                                                                                                                                        |  
| 15     | File IO:  You program is able to open encode/decode and save a file correctly.  Including some form of storing the a representation of the huffman tree in the encoded file.                                                                                            |        
| 15     | Large Files:  Your program is capable of handling large file by incrementally reading in the file while creating and encoding/decoding the Huffman tree.  In other words it should not read the entire document into memory when compressing or decompressing.          |       
| 10     | Short write up, appended to this readme, describing both how to use your program and how it is implemented.                                                                                                                                                             |        
| 40     | Good coding practices, including: self-commenting variable names, one statement per line, properly indenting and spacing, good  descriptive comments, and a lack of coding errors like memory leaks. **Create documenting comments for each method public and private** |



## Enter you description below:

#### Compression Process
1. Read the input file (`readFile`) in binary mode, handling file I/O errors with appropriate error messages.
2. Build a frequency table (`buildCharacterFrequencyTable`) using a range-based `for` loop to count character occurrences.
3. Construct a Huffman tree (`createHuffmanTree`) using a `std::priority_queue` with a custom `compareWeights` comparator to merge lowest-frequency nodes (min-heap).
4. Generate Huffman codes (`generateBitString`, `accessLeafNode`) via recursive pre-order traversal (0 for left, 1 for right).
5. Create a header (`generateHeader`) with the total bitstring length and `ascii:bitstring` mappings, where `ascii` is the character’s ASCII value (e.g., `49\n103:0|111:10|...\n` for `"gogopher"`).
6. Write the header and encoded bitstring (`insertEncodedData`) to a `Storage` object.
7. Free the tree memory (`deleteTree`) using post-order traversal.

#### Decompression Process
1. Open the compressed file (`openStorageForReading`) using `Storage`, handling file I/O errors.
2. Read the header (`readHeader`) containing the bitstring length and Huffman code mappings.
3. Parse the bitstring length (`parseBitstringLength`) using `std::stoul` with `try-catch` for error handling.
4. Parse Huffman code mappings (`parseHeader`) by splitting segments (`ascii:code`), validating ASCII values (0–255) with `std::stoi` and `try-catch`, checking bitstrings with `std::all_of`, and skipping invalid segments.
5. Rebuild the Huffman tree (`rebuildTree`) by creating nodes for each code path.
6. Extract the encoded bitstring (`extractBitstring`) from `Storage`.
7. Decode the bitstring (`decodeText`) by traversing the tree (0 for left, 1 for right) and collecting characters at leaf nodes, ignoring invalid bits.
8. Write the decoded text (`writeFile`) to the output file, handling file I/O errors.
9. Free the tree memory (`deleteTree`) using post-order traversal and close `Storage`.


#### Notable Features:

 **Error Handling**:
  - Validates header segments in `parseHeader` using `try-catch` for `std::stoi` and lambdas (`std::find_if` to trim whitespace, `std::all_of` to check bitstrings).
  - Skips invalid bits in `decodeText` with warning messages.
    
 **Algorithmic Constructs**:
  - Uses a `std::priority_queue` with `compareWeights` for efficient Huffman tree construction.
  - Employs lambdas in `parseHeader` for whitespace trimming and bitstring validation


