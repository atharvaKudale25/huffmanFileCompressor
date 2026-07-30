#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <map>
#include <cstdint>
#include <string>

#include "../include/node.h"

using namespace std;

Node *makeHuffmanTree(const map<unsigned char, uint32_t> &freq);
map<unsigned char, string> giveEncodedCodes(Node *root);
void destroyTree(Node* root);

#endif