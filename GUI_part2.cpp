//this is the second part of the GUI interface
//when the user clicks Run, it checks the chosen file or folder
//then runs the program to compress or decompress each file
//and shows the results in the window 
//Written with the help of AI.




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


