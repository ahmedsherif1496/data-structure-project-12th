//this code is written by the help of ai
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

    void heapifyDown(int i)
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

    Node* extractMin()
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
};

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

void deleteTree(Node* node)
{
    if (node == nullptr)
        return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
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

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <shlobj.h>
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#define ID_INPUT          101
#define ID_BROWSE_FILE    102
#define ID_BROWSE_FOLDER  103
#define ID_COMPRESS       104
#define ID_DECOMPRESS     105
#define ID_OUTPUT         106
#define ID_BROWSE_OUTPUT  107
#define ID_RUN            108

HWND hInput, hOutput, hCompress, hStatus, hLog;

string getText(HWND box)
{
    char buffer[1024] = "";
    GetWindowTextA(box, buffer, sizeof(buffer));
    return buffer;
}

void addToLog(string text)
{
    string fixed;
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] == '\n' && (i == 0 || text[i - 1] != '\r'))
            fixed += '\r';
        fixed += text[i];
    }
    int length = GetWindowTextLengthA(hLog);
    SendMessageA(hLog, EM_SETSEL, length, length);
    SendMessageA(hLog, EM_REPLACESEL, FALSE, (LPARAM)fixed.c_str());
}

bool endsWith(string s, string ending)
{
    return s.size() >= ending.size() &&
           _stricmp(s.c_str() + s.size() - ending.size(), ending.c_str()) == 0;
}

string removeLastSlash(string p)
{
    while (p.size() > 3 && (p[p.size() - 1] == '\\' || p[p.size() - 1] == '/'))
        p.erase(p.size() - 1);
    return p;
}

void browseFile(HWND window)
{
    char file[MAX_PATH] = "";
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = window;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (SendMessageA(hCompress, BM_GETCHECK, 0, 0) == BST_CHECKED)
        ofn.lpstrFilter = "All files (*.*)\0*.*\0";
    else
        ofn.lpstrFilter = "Compressed files (*.com)\0*.com\0All files (*.*)\0*.*\0";

    if (GetOpenFileNameA(&ofn))
        SetWindowTextA(hInput, file);
}

void browseFolder(HWND window, HWND targetBox, const char* title)
{
    char folder[MAX_PATH] = "";
    BROWSEINFOA bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.hwndOwner = window;
    bi.lpszTitle = title;
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

    LPITEMIDLIST item = SHBrowseForFolderA(&bi);
    if (item != NULL)
    {
        if (SHGetPathFromIDListA(item, folder))
            SetWindowTextA(targetBox, folder);
        CoTaskMemFree(item);
    }
}

#endif

#ifdef _WIN32

bool runCLI(string arguments, string& output)
{
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    string command = "\"" + string(exePath) + "\" " + arguments;

    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    HANDLE readEnd, writeEnd;
    CreatePipe(&readEnd, &writeEnd, &sa, 0);
    SetHandleInformation(readEnd, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = writeEnd;
    si.hStdError = writeEnd;

    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));

    char* cmd = new char[command.size() + 1];
    lstrcpyA(cmd, command.c_str());
    BOOL started = CreateProcessA(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW,
                                  NULL, NULL, &si, &pi);
    delete[] cmd;
    CloseHandle(writeEnd);

    if (!started)
    {
        CloseHandle(readEnd);
        output = "Could not start the CLI.\n";
        return false;
    }

    char buffer[4096];
    DWORD bytesRead;
    output = "";
    while (ReadFile(readEnd, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead > 0)
        output.append(buffer, bytesRead);

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(readEnd);
    return exitCode == 0;
}

bool processFile(string file, bool compress, string outDir)
{
    string args = string(compress ? "-c" : "-d") + " \"" + file + "\"";
    if (!outDir.empty())
        args += " -o \"" + removeLastSlash(outDir) + "\"";

    addToLog("> Application.exe " + args + "\n");
    string output;
    bool ok = runCLI(args, output);
    addToLog(output + "\n");
    return ok;
}

void onRun(HWND window)
{
    string input = removeLastSlash(getText(hInput));
    string outDir = getText(hOutput);
    bool compress = SendMessageA(hCompress, BM_GETCHECK, 0, 0) == BST_CHECKED;

    DWORD attributes = GetFileAttributesA(input.c_str());
    if (input.empty() || attributes == INVALID_FILE_ATTRIBUTES)
    {
        MessageBoxA(window, "Please choose a file or folder that exists.", "Huffman", MB_ICONWARNING);
        return;
    }
    if (!outDir.empty() && !(GetFileAttributesA(outDir.c_str()) & FILE_ATTRIBUTE_DIRECTORY))
    {
        MessageBoxA(window, "The output folder does not exist.", "Huffman", MB_ICONWARNING);
        return;
    }

    SetWindowTextA(hLog, "");
    SetWindowTextA(hStatus, "Status: working...");
    int good = 0, bad = 0;

    if (attributes & FILE_ATTRIBUTE_DIRECTORY)
    {
        WIN32_FIND_DATAA found;
        HANDLE search = FindFirstFileA((input + "\\*").c_str(), &found);
        if (search != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    continue;
                string name = found.cFileName;
                bool isCom = endsWith(name, ".com");
                bool isCod = endsWith(name, ".cod");
                if (compress && (isCom || isCod)) continue;
                if (!compress && !isCom) continue;

                if (processFile(input + "\\" + name, compress, outDir)) good++;
                else bad++;
            } while (FindNextFileA(search, &found));
            FindClose(search);
        }
    }
    else
    {
        if (processFile(input, compress, outDir)) good++;
        else bad++;
    }

    char status[200];
    if (good + bad == 0)
        lstrcpyA(status, "Status: no suitable files found");
    else
        wsprintfA(status, "Status: %s  (%d succeeded, %d failed)",
                  bad == 0 ? "SUCCESS" : "FINISHED WITH ERRORS", good, bad);
    SetWindowTextA(hStatus, status);
    MessageBoxA(window, status + 8, "Huffman", bad == 0 && good > 0 ? MB_ICONINFORMATION : MB_ICONERROR);
}

#endif

#ifdef _WIN32

HWND addControl(HWND parent, const char* type, const char* text, DWORD style,
                int x, int y, int width, int height, int id)
{
    return CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style, x, y, width, height,
                         parent, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
}

BOOL CALLBACK setFont(HWND control, LPARAM font)
{
    SendMessageA(control, WM_SETFONT, (WPARAM)font, TRUE);
    return TRUE;
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        addControl(window, "STATIC", "1) Choose a file or a folder:", 0, 15, 12, 400, 18, 0);
        hInput = addControl(window, "EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 15, 32, 400, 24, ID_INPUT);
        addControl(window, "BUTTON", "Browse File...", BS_PUSHBUTTON, 425, 31, 100, 26, ID_BROWSE_FILE);
        addControl(window, "BUTTON", "Browse Folder...", BS_PUSHBUTTON, 530, 31, 110, 26, ID_BROWSE_FOLDER);

        addControl(window, "STATIC", "2) Choose the operation:", 0, 15, 70, 400, 18, 0);
        hCompress = addControl(window, "BUTTON", "Compress", BS_AUTORADIOBUTTON | WS_GROUP, 15, 90, 120, 22, ID_COMPRESS);
        addControl(window, "BUTTON", "Decompress", BS_AUTORADIOBUTTON, 150, 90, 120, 22, ID_DECOMPRESS);
        SendMessageA(hCompress, BM_SETCHECK, BST_CHECKED, 0);

        addControl(window, "STATIC", "3) Output folder (leave empty = same folder as the input):", 0, 15, 125, 500, 18, 0);
        hOutput = addControl(window, "EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 15, 145, 400, 24, ID_OUTPUT);
        addControl(window, "BUTTON", "Browse...", BS_PUSHBUTTON, 425, 144, 100, 26, ID_BROWSE_OUTPUT);

        addControl(window, "BUTTON", "Run", BS_DEFPUSHBUTTON, 15, 185, 120, 32, ID_RUN);
        hStatus = addControl(window, "STATIC", "Status: ready", 0, 150, 193, 490, 20, 0);

        hLog = addControl(window, "EDIT", "", WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
                          15, 230, 625, 220, 0);

        EnumChildWindows(window, setFont, (LPARAM)GetStockObject(DEFAULT_GUI_FONT));
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_BROWSE_FILE:   browseFile(window); break;
        case ID_BROWSE_FOLDER: browseFolder(window, hInput, "Choose a folder"); break;
        case ID_BROWSE_OUTPUT: browseFolder(window, hOutput, "Choose the output folder"); break;
        case ID_RUN:           onRun(window); break;
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}

void runGUI()
{
    FreeConsole();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    WNDCLASSA wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "HuffmanWindow";
    RegisterClassA(&wc);

    HWND window = CreateWindowA("HuffmanWindow", "Huffman Compressor - ECE2103",
                                WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                CW_USEDEFAULT, CW_USEDEFAULT, 670, 505,
                                NULL, NULL, wc.hInstance, NULL);
    ShowWindow(window, SW_SHOW);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        if (!IsDialogMessageA(window, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    CoUninitialize();
}
#endif

void printUsage()
{
    cout << "Usage:" << endl;
    cout << "  Application.exe -c <inputfile>   [-o <outputFolder>]" << endl;
    cout << "  Application.exe -d <file.com>    [-o <outputFolder>]" << endl;
    cout << "  Application.exe                  (opens the window)" << endl;
}

int main(int argc, char* argv[])
{
    if (argc == 1)
    {
#ifdef _WIN32
        runGUI();
        return 0;
#else
        printUsage();
        return 1;
#endif
    }

    if (argc != 3 && argc != 5)
    {
        printUsage();
        return 1;
    }

    string option = argv[1];
    string path = argv[2];
    string outDir = "";
    if (argc == 5)
    {
        if (string(argv[3]) != "-o")
        {
            printUsage();
            return 1;
        }
        outDir = argv[4];
    }

    bool ok;
    if (option == "-c")
        ok = compressFile(path, outDir);
    else if (option == "-d")
        ok = decompressFile(path, outDir);
    else
    {
        printUsage();
        return 1;
    }

    cout << (ok ? "SUCCESS" : "FAILED") << endl;
    return ok ? 0 : 1;
}
