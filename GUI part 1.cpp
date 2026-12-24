// This part sets up the Windows GUI: control IDs and window handles, helpers for
 // reading text, logging and checking paths, and the file/folder browse dialogs.
 // Written with the help of AI.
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
