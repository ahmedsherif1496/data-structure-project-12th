//  Decompression p1: insertCode().
// Puts one code from the .cod file back into the Huffman tree:
// '0' goes left, '1' goes right, missing nodes are created, and the
// character is stored at the end of the path.
// This part of the code was written with the help of AI
bool insertCode(Node* root, string code, unsigned char ch)
{
    if (code.empty())
        return false;

    Node* current = root;
    for (size_t i = 0; i < code.size(); i++)
    {
        if (code[i] == '0')
        {
            if (current->left == nullptr)
                current->left = new Node(0, 0);
            current = current->left;
        }
        else if (code[i] == '1')
        {
            if (current->right == nullptr)
                current->right = new Node(0, 0);
            current = current->right;
        }
        else
        {
            return false;
        }
    }
    current->ch = ch;
    return true;
}

