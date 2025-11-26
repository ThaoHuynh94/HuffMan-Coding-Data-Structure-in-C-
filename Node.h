#ifndef NODE_H
#define NODE_H



//Struct Node: with only attributes

struct Node {



    //this is for LEAF node

    //Node('a', 5);

    // letter = 'a', weight = 5, zero = nullptr, one = nullptr

    Node(char letter, int weight) {
        this->letter = letter;
        this->weight = weight;
        this->zero = nullptr;
        this->one = nullptr;
        this->code = "";
    }

    //this is for NON-LEAF node - INTERNAL NODE
    //Node('\0', 14, node1, node2);

    // letter = '\0' (no character),

    // weight = 14, zero = node1 (left child), one = node2(right child)
    // Internal nodes don't represent specific characters
    // they just combine the frequencies of their child nodes.


    Node(char letter, int weight, Node *zero, Node *one) {
        this->letter = letter;
        this->weight = weight;
        this->zero = zero;
        this->one = one;
        this->code = "";
    }

    //properties

    char letter;        // letter character to be stored

    //the "zero" and "one" pointers will store references to the left and right child nodes
    Node* zero;
    Node* one;

    int weight;         // count for how many times the character is used in the file -> "frequency"

    std::string code;   // binary string code created from the huffman tree , like 0000 or 010


};


#endif //NODE_H


#ifndef COMPARE_WEIGHTS
#define COMPARE_WEIGHTS
/**
 * Class needed for the to compare Nodes in the priority queue
 * @see https://www.geeksforgeeks.org/stl-priority-queue-for-structure-or-class/
 */

//Huffman Coding requires a min-heap
//It repeatedly merges the two smallest frequency nodes.


// Struct compareWeights: with only function member

struct compareWeights{


    bool operator()(Node* const& lhs, Node* const& rhs){
        return lhs->weight > rhs->weight;
    }


    //When we compare lhs->weight and rhs->weight
    // the function returns true if lhs->weight is greater than rhs->weight

    //This comparison triggers a reordering within the heap structure.
    //If lhs is greater than rhs,
    // it indicates that lhs should move down in the heap and rhs should move up
    // This ensures that, after the comparison,
    // the heap maintains its property: the smaller element is always closer to the root.


};
#endif // COMPARE_WEIGHTS


