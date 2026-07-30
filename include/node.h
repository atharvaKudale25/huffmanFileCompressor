#ifndef NODE_H
#define NODE_H

#include <cstdint>

class Node
{

public:
    unsigned char character;
    uint32_t frequency;
    Node *left;
    Node *right;

    Node(unsigned char c, uint32_t f)
    {
        this->character = c;
        this->frequency = f;
        left = nullptr;
        right = nullptr;
    }

    Node(uint32_t f)
    {
        this->character = '\0';
        this->frequency = f;
        left = nullptr;
        right = nullptr;
    }
};

#endif
