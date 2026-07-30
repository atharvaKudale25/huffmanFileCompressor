#include <string>
#include <fstream>
using namespace std;

long long getFileSize(const string &filePath)
{
    ifstream in(filePath, ios::binary);

    if (!in)
        return -1; 

    in.seekg(0,ios::end);


    long long size= in.tellg();
    in.close();
    return size;
}