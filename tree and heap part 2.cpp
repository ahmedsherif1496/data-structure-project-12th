// This part completes the MinHeap (heapifyDown and extractMin), counts how often
 // each byte appears in a file, builds the Huffman tree and generates the codes.
 // Written with the help of AI.
void MinHeap::heapifyDown(int i)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < count && arr[left]->freq < arr[smallest]->freq)
            smallest = left;
        if (right < count && arr[right]->freq < arr[smallest]->freq)
            smallest = right;

        if (smallest == i)
            break;

        swapNodes(i, smallest);
        i = smallest;
    }
}

Node* MinHeap::extractMin()
{
    if (count == 0)
        return nullptr;

    Node* minNode = arr[0];
    count--;
    if (count > 0)
    {
        arr[0] = arr[count];
        heapifyDown(0);
    }
    return minNode;
}

bool buildFrequencyTable(string path, unsigned long long freq[256], unsigned long long& totalBytes)
{
    for (int i = 0; i < 256; i++)
        freq[i] = 0;
    totalBytes = 0;

    ifstream in(path.c_str(), ios::binary);
    if (!in)
        return false;

    char c;
    while (in.get(c))
    {
        freq[(unsigned char)c]++;
        totalBytes++;
    }
    return true;
}

Node* buildHuffmanTree(unsigned long long freq[256])
{
    MinHeap heap;

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
            heap.insert(new Node((unsigned char)i, freq[i]));
    }

    if (heap.size() == 0)
        return nullptr;

    while (heap.size() > 1)
    {
        Node* a = heap.extractMin();
        Node* b = heap.extractMin();
        heap.insert(new Node(0, a->freq + b->freq, a, b));
    }
    return heap.extractMin();
}

void generateCodes(Node* node, string path, string codes[256])
{
    if (node == nullptr)
        return;

    if (node->isLeaf())
    {
        codes[node->ch] = path;
        return;
    }
    generateCodes(node->left, path + "0", codes);
    generateCodes(node->right, path + "1", codes);
}
