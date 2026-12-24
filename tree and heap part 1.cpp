// Part 1 - Data structures and the Huffman tree.
// Defines the tree node and our own min-heap, counts how many times each
// character appears, builds the Huffman tree, and generates the 0/1 code
// for every character.
// This part of the code was written with the help of AI 
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

struct Node
{
    unsigned char ch;
    unsigned long long freq;
    Node* left;
    Node* right;

    Node(unsigned char c, unsigned long long f, Node* l = nullptr, Node* r = nullptr)
    {
        ch = c;
        freq = f;
        left = l;
        right = r;
    }

    bool isLeaf()
    {
        return left == nullptr && right == nullptr;
    }
};

class MinHeap
{
private:
    Node* arr[256];
    int count;

    void swapNodes(int a, int b)
    {
        Node* temp = arr[a];
        arr[a] = arr[b];
        arr[b] = temp;
    }

    void heapifyUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (arr[i]->freq < arr[parent]->freq)
            {
                swapNodes(i, parent);
                i = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int i);

public:
    MinHeap()
    {
        count = 0;
    }

    int size()
    {
        return count;
    }

    void insert(Node* node)
    {
        arr[count] = node;
        heapifyUp(count);
        count++;
    }

    Node* extractMin();
};

void deleteTree(Node* node)
{
    if (node == nullptr)
        return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
