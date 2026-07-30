#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <queue>
#include <vector>
#include <cstdint>

#include "../include/compress.h"
#include "../include/huffman.h"
#include "../include/node.h"
#include "../include/fileInfo.h"

using namespace std;

int compress(string &inputFile)
{
    string inputFilePath = "../input/" + inputFile;
    ifstream in(inputFilePath, ios::binary);
    if (!in)
    {
        cout << "File Not Found";
        return 1;
    }
    map<unsigned char, uint32_t> freq;

    unsigned char byteOfInputFile;
    uint64_t originalFileSize = 0;
    while (in.read(reinterpret_cast<char *>(&byteOfInputFile), 1))
    {
        freq[byteOfInputFile]++;
        originalFileSize++;
    }
    if(originalFileSize==0){
        cout <<"Nothing to compress\n";
        return 0;
    }

    Node *root = makeHuffmanTree(freq);
    map<unsigned char, string> encodedCodes = giveEncodedCodes(root);
    destroyTree(root);

    in.clear();
    in.seekg(0);
    string outputFile = inputFile.substr(0, inputFile.find_last_of('.')) + ".huff";

    uint16_t lengthOfInputFileName = inputFile.size();

    string outputFilePath = "../output/" + outputFile;
    ofstream out(outputFilePath, ios::binary);
    if (!out)
    {
        cout << "Failed to create output file.\n";
        return 1;
    }

    string key = "huffmanEncoded";

    for (auto &letterOfKey : key)
    {
        out.write(reinterpret_cast<char *>(&letterOfKey), 1);
    }

    out.write(reinterpret_cast<char *>(&originalFileSize), sizeof(originalFileSize));

    out.write(reinterpret_cast<char *>(&lengthOfInputFileName), sizeof(lengthOfInputFileName));
    out.write(inputFile.data(), lengthOfInputFileName);

    uint32_t noOfUniqueCharacters = freq.size();
    out.write(reinterpret_cast<char *>(&noOfUniqueCharacters), sizeof(noOfUniqueCharacters));

    for (auto &charAndFreq : freq)
    {
        unsigned char character = charAndFreq.first;
        auto frequency = charAndFreq.second;
        out.write(reinterpret_cast<char *>(&character), sizeof(character));
        out.write(reinterpret_cast<char *>(&frequency), sizeof(frequency));
    }

    unsigned char outputByte = 0;
    int noOfBitsFinalled = 0;
    unsigned char currInputByte;

    while (in.read(reinterpret_cast<char *>(&currInputByte), 1))
    {

        string &currEncodedInputByte = encodedCodes[currInputByte];

        for (auto &bit : currEncodedInputByte)
        {
            if (bit == '1')
            {
                outputByte = outputByte | (1 << noOfBitsFinalled);
            }
            noOfBitsFinalled++;
            if (noOfBitsFinalled == 8)
            {
                out.write(reinterpret_cast<char *>(&outputByte), 1);
                outputByte = 0;
                noOfBitsFinalled = 0;
            }
        }
    }
    if (noOfBitsFinalled)
    {
        out.write(reinterpret_cast<char *>(&outputByte), 1);
    }

    in.close();
    out.close();
    long long originalSize = getFileSize(inputFilePath);
    long long compressedSize = getFileSize(outputFilePath);
    cout << "Input file: " + inputFile << endl;
    cout << "Original size:" << originalFileSize << "B" << endl;
    cout << "Compressed size:" << compressedSize << "B" << endl;
    cout << "Compression Ratio:" << ((compressedSize * 100.0) / originalFileSize) << "%\n";
    cout << "space saved :" << (((originalFileSize - compressedSize) * 100.0) / originalFileSize) << "%\n";
    cout << "Output File:" << outputFile << endl;
    return 0;
}
