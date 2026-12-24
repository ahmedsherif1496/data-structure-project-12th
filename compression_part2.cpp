//the rest of the compressfile() writes the code table to the end,
//it saves the code in the .cod file and saves compressed data in the .com file 
//and then shows the file size before and after compressiom
//Written with the help of AI.





if (!cod)
    {
        cout << "ERROR: cannot create " << codPath << endl;
        return false;
    }
    cod << "HUFFMAN\n" << originalSize << "\n" << padding << "\n" << symbolCount << "\n";
    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
            cod << i << " " << codes[i] << "\n";
    }
    cod.close();
    ifstream in(inputPath.c_str(), ios::binary);
    ofstream out(comPath.c_str(), ios::binary);
    if (!out)
    {
        cout << "ERROR: cannot create " << comPath << endl;
        return false;
    }
    unsigned char current = 0;
    int bitCount = 0;
    char c;
    while (in.get(c))
    {
        string code = codes[(unsigned char)c];
        for (size_t k = 0; k < code.size(); k++)
        {
            current = current << 1;
            if (code[k] == '1')
                current = current | 1;
            bitCount++;
            if (bitCount == 8)
            {
                out.put((char)current);
                current = 0;
                bitCount = 0;
            }
        }
    }
    if (bitCount > 0)
    {
        current = current << (8 - bitCount);
        out.put((char)current);
    }
    out.close();
    cout << "Original size  : " << originalSize << " bytes" << endl;
    cout << "Compressed size: " << (totalBits + 7) / 8 << " bytes" << endl;
    cout << "Created: " << comPath << endl;
    cout << "Created: " << codPath << endl;
    return true;
}
