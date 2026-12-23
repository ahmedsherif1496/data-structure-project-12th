// ############################################################################
//  PART 5  -  PERSON 2  -  GUI 2/3: running the CLI from the window, the Run button
// ############################################################################

#ifdef _WIN32

// ---------------------------------------------------------------------------
// Run THIS program again with CLI arguments (e.g.  -c "file")
// and collect everything it prints. Returns true if it succeeded.
// ---------------------------------------------------------------------------
bool runCLI(string arguments, string& output)
{
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);       // path of this .exe
    string command = "\"" + string(exePath) + "\" " + arguments;

    // A pipe: the CLI writes into writeEnd, we read from readEnd.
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

    // Read what the CLI prints
    char buffer[4096];
    DWORD bytesRead;
    output = "";
    while (ReadFile(readEnd, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead > 0)
        output.append(buffer, bytesRead);

    // Wait until it finishes and read its exit code (0 = success)
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(readEnd);
    return exitCode == 0;
}

// Process one file through the CLI and show the result in the log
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

// ---------------------------------------------------------------------------
// "Run" button
// ---------------------------------------------------------------------------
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
        // A FOLDER: process every suitable file inside it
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
                if (compress && (isCom || isCod)) continue;   // already compressed
                if (!compress && !isCom) continue;            // decompress only .com

                if (processFile(input + "\\" + name, compress, outDir)) good++;
                else bad++;
            } while (FindNextFileA(search, &found));
            FindClose(search);
        }
    }
    else
    {
        // A single FILE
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

#endif // _WIN32


