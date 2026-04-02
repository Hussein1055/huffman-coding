#ifndef HUFFMAN_H_INCLUDED
#define HUFFMAN_H_INCLUDED

#include <string>
#include <vector>
#include <queue>
#include <bitset>

#include "huffnode.h"

using namespace std;

class huffman
{

public:

    huffman();

    void buildTree(const string& characters, const vector<int>& charFreq);
    void generateCodes();
    void listCodes();
    void writeTree();
    string Compress(string str);
    string Decompress(string bits);

private:

    int numChars;
    int numLeaves;
    int treeSize;

    //Huffman tree is stored in a vector of huffNode's
    vector<huffNode> tree;
    //Vector holding the locations of the characters (leaf nodes) in the Huffman tree
    vector<int> charLoc;


    //String of characters used to generate the Huffman tree
    string characters;
    //Corresponding frequencies for the characters
    vector<int> charFreq;

};

huffman::huffman()
{
    numChars = 0;
    numLeaves = 0;
    treeSize = 0;
    charLoc.resize(256);
}

void huffman::buildTree(const string& chars, const vector<int>& freqs)
{

    //priority queue used to build Huffman tree
    priority_queue<huffNode, vector<huffNode>, greater<huffNode> > huffPQ;

    characters = chars;
    charFreq = freqs;
    numChars = chars.length();
    numLeaves = numChars;
    treeSize = 2 * numLeaves - 1;

    tree.resize(treeSize);

    // Create leaf nodes and push to priority queue
    for (int i = 0; i < numLeaves; i++)
    {
        tree[i].ch = chars[i];
        tree[i].freq = freqs[i];
        tree[i].index = i;
        charLoc[(unsigned char)chars[i]] = i;
        huffPQ.push(tree[i]);
    }

    // Build tree by combining two smallest nodes
    for (int i = numLeaves; i < treeSize; i++)
    {
        huffNode left = huffPQ.top(); huffPQ.pop();
        huffNode right = huffPQ.top(); huffPQ.pop();

        tree[i].freq = left.freq + right.freq;
        tree[i].left = left.index;
        tree[i].right = right.index;
        tree[i].index = i;

        tree[left.index].parent = i;
        tree[right.index].parent = i;

        huffPQ.push(tree[i]);
    }
}


void huffman::generateCodes()
{
    int root = treeSize - 1;

    for (int i = 0; i < numLeaves; i++)
    {
        string code = "";
        int current = i;
        int par = tree[current].parent;

        while (current != root)
        {
            if (tree[par].left == current)
                code = "0" + code;
            else
                code = "1" + code;
            current = par;
            par = tree[current].parent;
        }

        tree[i].bitCode = code;
        tree[i].numBits = code.length();
    }
}


void huffman::listCodes()
{
    cout << "Huffman Codes" << endl;
    for (int i = 0; i < numLeaves; i++)
    {
        cout << tree[i].ch << " " << tree[i].bitCode << endl;
    }
    cout << endl;
}


void huffman::writeTree()
{
    cout << "Huffman Tree" << endl;
    cout << "index\tch\tfreq\tleft\tright\tparent\tnumBits bitCode" << endl;
    for (int i = 0; i < treeSize; i++)
    {
        cout << i << "\t";
        if (i < numLeaves)
            cout << tree[i].ch;
        cout << "\t" << tree[i].freq << "\t" << tree[i].left << "\t"
             << tree[i].right << "\t" << tree[i].parent << "\t"
             << tree[i].numBits;
        if (tree[i].numBits > 0)
            cout << "\t" << tree[i].bitCode;
        cout << endl;
    }
    cout << endl;
}

string huffman::Compress(string str)
{
    string result = "";
    for (int i = 0; i < (int)str.length(); i++)
    {
        int loc = charLoc[(unsigned char)str[i]];
        result += tree[loc].bitCode;
    }
    return result;
}

string huffman::Decompress(string bits)
{
    string result = "";
    int root = treeSize - 1;
    int current = root;

    for (int i = 0; i < (int)bits.length(); i++)
    {
        if (bits[i] == '0')
            current = tree[current].left;
        else
            current = tree[current].right;

        // If we reached a leaf node, output the character
        if (tree[current].left == NIL && tree[current].right == NIL)
        {
            result += tree[current].ch;
            current = root;
        }
    }
    return result;
}


#endif // HUFFMAN_H_INCLUDED
