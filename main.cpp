#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <bitset>

#include "huffnode.h"
#include "huffman.h"

using namespace std;

int main()
{
    string characters;
    vector<int> charFreq;
    characters = "etaoinsrhldcu";
    charFreq = {125,93,80,76,73,71,65,61,55,41,40,31,27};

    huffman huff1;

    huff1.buildTree(characters, charFreq);

    huff1.generateCodes();

    huff1.listCodes();

    huff1.writeTree();

    string charStr, bitCode;
    charStr = "end";
    bitCode = huff1.Compress(charStr);
    cout << "Compress" << endl;
    cout << charStr << " = " << bitCode << endl << endl;

    bitCode = "100010101010101000";
    charStr = huff1.Decompress(bitCode);
    cout << "Decompress" << endl;
    cout << bitCode << " = " << charStr << endl << endl;

    return 0;
}
