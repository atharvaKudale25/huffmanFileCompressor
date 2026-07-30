#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <queue>
#include <vector>
#include <cstdint>

#include "../include/decompress.h"
#include "../include/huffman.h"
#include "../include/node.h"
#include "../include/fileInfo.h"

using namespace std;

int decompress(string &inputFile)
{
    string inputFilePath = "../input/" + inputFile;
    ifstream in(inputFilePath, ios::binary);
    if (!in)
    {
        cout << "File Not Found\n";
        return 1;
    }
    string key;

    for (int i = 0; i < 14; i++)
    {
        unsigned char currentByte;
        if (!in.read(reinterpret_cast<char *>(&currentByte), 1))
        {
            cout << "Corrupted File\n";
            return 1;
        }
        key.push_back(currentByte);
    }

    if (key != "huffmanEncoded")
    {
        cout << "Invalid Huffman file\n";
        return 1;
    }

    uint64_t originalFileSize;
    if (!in.read(reinterpret_cast<char *>(&originalFileSize), sizeof(originalFileSize)))
    {
        cout << "Corrupted file\n";
        return 1;
    }

    uint16_t originalFileNameLength;

    if (!in.read(reinterpret_cast<char *>(&originalFileNameLength), sizeof(originalFileNameLength)))
    {
        cout << "Corrupted file\n";
        return 1;
    }

    string originalFileName(originalFileNameLength, '\0');

    if (!in.read(&originalFileName[0], originalFileNameLength))
    {
        cout << "Corrupted file\n";
        return 1;
    }

    originalFileName = "restored-" + originalFileName;
    string outputFilePath = "../output/" + originalFileName;

    uint32_t noOfUniqueCharacters;
    if (!in.read(reinterpret_cast<char *>(&noOfUniqueCharacters), sizeof(noOfUniqueCharacters)))
    {
        cout << "Corrupted file\n";
        return 1;
    }

    map<unsigned char, uint32_t> freq;
    for (int i = 0; i < noOfUniqueCharacters; i++)
    {
        unsigned char character;
        uint32_t frequency;
        if (!in.read(reinterpret_cast<char *>(&character), 1))
        {
            cout << "Corrupted file\n";
            return 1;
        }
        if (!in.read(reinterpret_cast<char *>(&frequency), sizeof(frequency)))
        {
            cout << "Corrupted file\n";
            return 1;
        }

        freq[character] = frequency;
    }

    Node *root = makeHuffmanTree(freq);
    Node *curr = root;

    ofstream out(outputFilePath, ios::binary);
    if (!out)
    {
        cout << "Failed to create output file.\n";
        return 1;
    }

    uint64_t noOfBytesRestored = 0;

    if (noOfUniqueCharacters > 1)
        while (noOfBytesRestored != originalFileSize)
        {
            unsigned char currByte;
            if (!in.read(reinterpret_cast<char *>(&currByte), 1))
            {
                cout << "Corrupted file\n";
                destroyTree(root);
                in.close();
                out.close();
                return 1;
            }

            for (int i = 0; i < 8; i++)
            {

                int leftOrRight = currByte & (1 << i);
                if (leftOrRight == 0)
                {
                    curr = curr->left;
                }
                else
                {
                    curr = curr->right;
                }
                if (curr->left == nullptr && curr->right == nullptr)
                {
                    unsigned char found = curr->character;
                    out.write(reinterpret_cast<char *>(&found), 1);
                    noOfBytesRestored++;
                    curr = root;
                    if (noOfBytesRestored == originalFileSize)
                    {
                        break;
                    }
                }
            }
        }

    else
    {
        if (noOfUniqueCharacters)
        {
            auto it = freq.begin();
            unsigned char c = it->first;
            for (int i = 0; i < it->second; i++)
            {
                out.write(reinterpret_cast<char *>(&c), 1);
            }
        }
    }

    destroyTree(root);
    in.close();
    out.close();
    long long recoveredSize = getFileSize(outputFilePath);
    long long compressedSize = getFileSize(inputFilePath);
    cout << "Input file: " + inputFile << endl;
    cout << "Compressed size:" << compressedSize << "B" << endl;
    cout << "Recovered size:" << recoveredSize << "B" << endl;
    cout << "Output File:" << originalFileName << endl;
    return 0;
}

