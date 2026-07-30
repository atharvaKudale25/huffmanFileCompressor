#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <cstdint>
#include <chrono>

#include "../include/compress.h"
#include "../include/decompress.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cout << "Usage:\n";
        cout << "compressor -c filename\n";
        cout << "decompressor -d filename\n";
        return 1;
    }
    
    auto start = chrono::high_resolution_clock::now();
    int status = 0;
    string what = argv[1];
    string inputFileName = argv[2];
    if (what == "-c")
    {
        status = compress(inputFileName);
        if (status)
        {
            return 1;
        }
        auto end = chrono::high_resolution_clock::now();

        cout << "time taken: "
             << chrono::duration_cast<chrono::milliseconds>(end - start).count()
             << " ms\n";
    }

    else if (what == "-d")
    {
        status = decompress(inputFileName);
        if (status)
        {
            return 1;
        }
        auto end = chrono::high_resolution_clock::now();

        cout << "time taken: "
             << chrono::duration_cast<chrono::milliseconds>(end - start).count()
             << " ms\n";
    }

    else
    {
        cout << "Invalid command\n";
        return 1;
    }
    return 0;
}