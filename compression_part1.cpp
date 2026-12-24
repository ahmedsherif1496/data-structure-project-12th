//getFileName()  : gets the file name from a path.
//joinPath()     : joins a folder and a file name.
//compressFile() : counts byte frequencies, builds Huffman codes,
//calculates padding and opens the .cod file.
//Written with the help of AI.



string getFileName(string path)
{
    size_t pos = path.find_last_of("/\\");
    if (pos == string::npos)
        return path;
    return path.substr(pos + 1);
}
string joinPath(string folder, string name)
{
    if (folder.empty())
        return name;
    char last = folder[folder.size() - 1];
    if (last == '\\' || last == '/')
        return folder + name;
    return folder + "\\" + name;
}
bool compressFile(string inputPath, string outDir)
{
    unsigned long long freq[256];
    unsigned long long originalSize;
    if (!buildFrequencyTable(inputPath, freq, originalSize))
    {
        cout << "ERROR: cannot open " << inputPath << endl;
        return false;
    }
    Node* root = buildHuffmanTree(freq);
    string codes[256];
    if (root != nullptr)
    {
        if (root->isLeaf())
            codes[root->ch] = "0";
        else
            generateCodes(root, "", codes);
    }
    deleteTree(root);
    unsigned long long totalBits = 0;
    int symbolCount = 0;
    for (int i = 0; i < 256; i++)
    {
        totalBits += freq[i] * codes[i].size();
        if (freq[i] > 0)
            symbolCount++;
    }
    int padding = (int)((8 - totalBits % 8) % 8);
    string basePath = outDir.empty() ? inputPath : joinPath(outDir, getFileName(inputPath));
    string comPath = basePath + ".com";
    string codPath = basePath + ".cod";
    ofstream cod(codPath.c_str(), ios::binary);
