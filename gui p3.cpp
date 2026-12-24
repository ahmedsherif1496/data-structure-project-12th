// GUI part 3 + main().
// Creates the window and its buttons and reacts to clicks (browse, run).
// main() opens the GUI when there are no arguments, otherwise it runs the
// command-line interface (-c to compress, -d to decompress).
// This part of the code was written with the help of ai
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
