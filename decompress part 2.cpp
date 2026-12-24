// Decompression p2: decompressFile().
// Reads the .cod file, rebuilds the Huffman tree with insertCode(), then reads
// the bits of the .com file and walks the tree to restore the original file.
// This part of the code was written with the help of ai
bool decompressFile(string comPath, string outDir)
{
    if (comPath.size() < 4 || comPath.substr(comPath.size() - 4) != ".com")
        comPath += ".com";
    string basePath = comPath.substr(0, comPath.size() - 4);
    string codPath = basePath + ".cod";
    string outPath = outDir.empty() ? basePath : joinPath(outDir, getFileName(basePath));

    ifstream cod(codPath.c_str(), ios::binary);
    if (!cod)
    {
        cout << "ERROR: cannot find " << codPath << endl;
        return false;
    }
    string header;
    unsigned long long originalSize;
    int padding, symbolCount;
    cod >> header >> originalSize >> padding >> symbolCount;
    if (header != "HUFFMAN" || symbolCount < 0 || symbolCount > 256)
    {
        cout << "ERROR: " << codPath << " is not a valid .cod file" << endl;
        return false;
    }

    Node* root = new Node(0, 0);
    for (int i = 0; i < symbolCount; i++)
    {
        int value;
        string code;
        cod >> value >> code;
        if (!cod || value < 0 || value > 255 || !insertCode(root, code, (unsigned char)value))
        {
            cout << "ERROR: damaged code table in " << codPath << endl;
            deleteTree(root);
            return false;
        }
    }
    cod.close();

    ifstream in(comPath.c_str(), ios::binary);
    if (!in)
    {
        cout << "ERROR: cannot open " << comPath << endl;
        deleteTree(root);
        return false;
    }
    ofstream out(outPath.c_str(), ios::binary);
    if (!out)
    {
        cout << "ERROR: cannot create " << outPath << endl;
        deleteTree(root);
        return false;
    }

    unsigned long long written = 0;
    Node* current = root;
    char c;
    while (written < originalSize && in.get(c))
    {
        unsigned char byte = (unsigned char)c;
        for (int b = 7; b >= 0 && written < originalSize; b--)
        {
            int bit = (byte >> b) & 1;
            current = (bit == 0) ? current->left : current->right;

            if (current == nullptr)
            {
                cout << "ERROR: the compressed file is damaged" << endl;
                deleteTree(root);
                return false;
            }
            if (current->isLeaf())
            {
                out.put((char)current->ch);
                written++;
                current = root;
            }
        }
    }
    out.close();
    deleteTree(root);

    if (written != originalSize)
    {
        cout << "ERROR: the compressed file is incomplete" << endl;
        return false;
    }
    cout << "Restored " << written << " bytes" << endl;
    cout << "Created: " << outPath << endl;
    return true;
}
