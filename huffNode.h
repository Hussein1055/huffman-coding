#ifndef HUFFNODE_H_INCLUDED
#define HUFFNODE_H_INCLUDED

#include <string>

using namespace std;

//NIL represents empty subtree
const short NIL = -1;

class huffNode
{
public:

    unsigned char ch;
    short left, right;
    int freq;
    int index;
    int parent;
    int numBits;
    string bitCode;

    huffNode();

    friend bool operator> (huffNode lhs, huffNode rhs);
};


huffNode::huffNode()
{
    ch = 0;
    left = NIL;
    right = NIL;
    freq = 0;
    index = 0;
    parent = 0;
    numBits = 0;
    bitCode = "";
}


bool operator>(huffNode lhs, huffNode rhs)
{
    return lhs.freq > rhs.freq;
}

#endif // HUFFNODE_H_INCLUDED
