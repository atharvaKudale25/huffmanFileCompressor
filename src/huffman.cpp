#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <queue>
#include <vector>
#include <cstdint>

#include "../include/huffman.h"
#include "../include/node.h"

using namespace std;

class CompareNodesByFreq
{
public:
    bool operator()(const Node *a, const Node *b)
    {
        if (a->frequency != b->frequency)
            return a->frequency > b->frequency;
        else
            return a->character > b->character;
    }
};

Node *makeHuffmanTree(const map<unsigned char, uint32_t> &freq)
{
    priority_queue<Node *, vector<Node *>, CompareNodesByFreq> pq;
    for (auto &charAndFreq : freq)
    {
        Node *temp = new Node(charAndFreq.first, charAndFreq.second);
        pq.push(temp);
    }
    if (pq.empty())
    {
        return nullptr;
    }
    while (pq.size() > 1)
    {
        Node *firstMinNodeByFreq = pq.top();
        pq.pop();
        Node *secondMinNodeByFreq = pq.top();
        pq.pop();

        Node *combinedNode = new Node(firstMinNodeByFreq->frequency + secondMinNodeByFreq->frequency);
        combinedNode->left = firstMinNodeByFreq;
        combinedNode->right = secondMinNodeByFreq;
        pq.push(combinedNode);
    }
    Node *root = pq.top();
    pq.pop();
    return root;
}

void helperFunctionForEncoding(Node *root, string &s, map<unsigned char, string> &encoded)
{

    if (!root)
    {
        return;
    }
    if (root->left == nullptr && root->right == nullptr)
    {
        encoded[root->character] = s;
        return;
    }

    s.push_back('0');
    helperFunctionForEncoding(root->left, s, encoded);
    s.pop_back();
    s.push_back('1');
    helperFunctionForEncoding(root->right, s, encoded);
    s.pop_back();
}

map<unsigned char, string> giveEncodedCodes(Node *root)
{
    map<unsigned char, string> encoded;
    string s = "";
    helperFunctionForEncoding(root, s, encoded);
    return encoded;
}

void destroyTree(Node *root)
{
    if (!root)
        return;

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}