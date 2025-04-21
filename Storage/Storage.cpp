#include "Storage.h"

Storage::Storage() {
    // set the buffer to empty.
    buffer = "";
}
bool Storage::open(std::string file_name, std::string mode) {
    // Open the file in read or write mode.
    if ("write" == mode ) {

        // We are creating a file at the given path to write binary data into it.
        // In this case, 'file' is the output destination.

        this->mode = "write";
        file.open(file_name, std::ios::out | std::ios::binary);

    } else if ("read" == mode) {
        this->mode = "read";

        // We are opening an existing file to read binary data from it.
        // In this case, 'file' is the input source.

        file.open(file_name, std::ios::in | std::ios::binary);

    } else {
        // Return false if the mode is neither "read" nor "write"
        return false;
    }

    // Return false if the file failed to open (e.g. path doesn't exist, permission denied, etc.)
    return !file.fail();
}


bool Storage::close() {

    // if the file is in write mode be sure to store the remaining buffer before closing the file.

    //f we’re in write mode, and there’s leftover data in the buffer (not enough bits to form a full byte = 8 bits),
    // then we need to handle that final partial byte.

    if (mode == "write" && buffer.size() > 0) {

        // create a bits variable for the last bit of bits

        //std::bitset<8> bits("101");
        // left-pads with 0s to make 8 bits:
        //it becomes :  bits = 00000101

        std::bitset<8> bits(buffer);

        // buffer.size() = 3
        //shift = 8 - 3 = 5;

        unsigned long shift = 8 - buffer.size();

        //We shift 00000101 to the left by 5
        //The <<= operator shifts bits to the left.

        //When you shift left using <<=, C++ pushes bits to the left
        // and fills the new right-side (least significant) positions with 0s.
        //now, Result: 10100000

        bits <<= shift;


        unsigned long value = bits.to_ulong();

        file.write(reinterpret_cast<const char*>(&value), 1);

    }
    // close the file
    file.close();
    return true;
}


//The setHeader function is to write essential information to the file in writing mode
//, it could be used to write the Huffman tree structure,
// character frequencies, or any other data necessary for decoding later.


//Header can be:
//The Huffman tree structure (serialized somehow as a string).
//Or a mapping of characters to Huffman codes (like 'A' → "101", 'B' → "001", etc.).
//Or any other metadata needed to interpret the data that follows.


void Storage::setHeader(std::string header) {

    //The first thing the setHeader function does is store the size of the input string
    // helps the decoding process know where the actual data begins and how to
    // handle any padding or extra bits that were added during encoding.


    unsigned int size = header.size();

    file.write(reinterpret_cast<const char*>(&size), 4);

    file << header;

}

std::string Storage::getHeader() {
    unsigned int size;
    file.read(reinterpret_cast<char *>(&size), 4);

    char header[size + 1];
    file.read(reinterpret_cast<char *>(&header), size);
    header[size] = '\0';
    std::string result = std::string(header);
    return result;
}

void Storage::insert(std::string binary_string) {
    // add the incoming string to the buffer string
    // std::cout << "--" << binary_string << std::endl;

    // Append bit string to the buffer
    buffer = buffer + binary_string;

    std::string bit_string;

    //allows the full 8-bit chunks to be processed and written to the file
    while(buffer.size() >= 8) {

        // extracts the first 8 bits from the buffer string and
        // stores them in the bit_string variable.

        bit_string = buffer.substr(0,8);

        // removes the first 8 bits from buffer after copying them into bit_string
        buffer = buffer.substr(8, buffer.size());

        //creating a bitset that can store 8 bits that we just extracted from "buffer"
        std::bitset<8> bits(bit_string);


        // converts the bitset to an unsigned long integer value
        // An unsigned long has the range of 0 to 4,294,967,295
        // in the context of writing just 8 bits (1 byte), the range is always 0–255,

        // In computing, a byte is typically 8 bits,
        // and it can be represented as an unsigned integer.

        //so this line convert8 bits into one byte
        //we use byte instead of bit because most systems are optimized to
        // work with data in units of bytes.

        //Formula to convert 8 bits into 1 byte:
        //Ex: 11010101 from b7(left most) to b0(right most)
        //b7 left most bit
        //D (decimal number = 1 byte)= b7*2^7 +  b6*2^6 +  b5*2^5 +  b4*2^4 +  b3*2^3
        //+  b2*2^2 +  b1*2^1 +  b0*2^0
        //= 1×128+1×64+0×32+1×16+0×8+1×4+0×2+1×1
        //= 213

        //By converting the bitset to an unsigned long,
        // we essentially take the 8 bits of data and store them in a numerical format (a byte, in this case)
        // that can be written to a file.

        //binary number 11010101 equals 213 in decimal

        unsigned long value = bits.to_ulong();


        //writes the integer value (converted from the 8-bit string) to the file
        //converts the address of value to a pointer to char (since file.write expects a pointer to char).
        //This line writes the 8-bit chunk (now stored as an integer) into the file

        //You are writing the integer (value) as raw binary data to the file.
        //The cast to const char* allows the file.write function to handle the data correctly (byte-by-byte).

        file.write(reinterpret_cast<const char*>(&value), 1);
    }



    //It processes 8 bits at a time.
    //Converts them into a byte (8-bit chunk).
    //Writes each byte to the file.

    //[4 bytes: Encoded Tree Size] [Encoded Tree Structure] [Bit String Data]

    //4 bytes (32 bits) can represent a large range of numbers

    //2^32 =4,294,967,296

    //This means the encoded tree structure can be up to 4 GB in size,
    // which is more than enough for most cases.


}


bool Storage::extract(std::string &binary_string) {
    // read the next 8 bits in to a char variable.
    unsigned char p;
    file.read(reinterpret_cast<char *>(&p), 1);
    // if it's the end of the file return false
    if (file.eof()) {
        return false;
    }
    // convert the char to a bitset
    std::bitset<8> bits(p);
    // convert the bitset to a binary string
    // and store it in the binary string variable
    binary_string = bits.to_string();
    // return true for success
    return true;
}
