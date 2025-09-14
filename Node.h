#ifndef NODE_H
#define NODE_H

#include <iostream>

// RULE integer < char // char Mayus << Char minus

class Node {
public:
    bool isInt;
    int intValue;
    char charValue;

    // Constructors
    Node(int v) : isInt(true), intValue(v), charValue(0), left(nullptr), right(nullptr), height(1) {}
    Node(char c) : isInt(false), intValue(0), charValue(c), left(nullptr), right(nullptr), height(1) {}

    // AVL tree stuff
    
    Node* left;
    Node* right;
    int height;

    // Overloaded operators for comparisons
    bool operator<(const Node& other) const {
        if (isInt && !other.isInt) return true;   // int < char
        if (!isInt && other.isInt) return false;  // char > int
        if (isInt && other.isInt) return intValue < other.intValue;
        return charValue < other.charValue;
    }

    bool operator>(const Node& other) const {
        if (isInt && !other.isInt) return false;  // int < char
        if (!isInt && other.isInt) return true;   // char > int
        if (isInt && other.isInt) return intValue > other.intValue;
        return charValue > other.charValue;
    }

    bool operator==(const Node& other) const {
        if (isInt != other.isInt) return false;
        return isInt ? (intValue == other.intValue)
                     : (charValue == other.charValue);
    }

    // Printing helper
    friend std::ostream& operator<<(std::ostream& os, const Node& n) {
        if (n.isInt) os << n.intValue;
        else os << n.charValue;
        return os;
    }

    Node& operator=(const Node& other) {
        if (this == &other) 
            return *this;

        this->isInt = other.isInt;
        this->intValue = other.intValue;
        this->charValue = other.charValue;
        this->height = other.height;

        // Just copy a node and leve in peace his subtree
        return *this;
    }

    // Printing function
    void print() const {
        if (isInt) std::cout << intValue;
        else std::cout << charValue;
    }
};

#endif