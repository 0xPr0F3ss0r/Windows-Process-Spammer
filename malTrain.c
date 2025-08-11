#include <stdio.h>
#include <windows.h>

// function used to tell process what program we should run
DWORD WINAPI ThreadFunction(LPVOID lpParam)
{
    Sleep(1000);
    return 0;
}
// function to start any process we want
void startProcess(char *process)
{
    STARTUPINFOA startupInfo;

    PROCESS_INFORMATION processInfo;

    ZeroMemory(&startupInfo, sizeof(startupInfo));

    startupInfo.cb = sizeof(startupInfo);

    ZeroMemory(&processInfo, sizeof(processInfo));

    BOOL createprocess = CreateProcessA(
        process,
        NULL,
        NULL,
        NULL,
        FALSE,
        CREATE_NEW_PROCESS_GROUP,
        NULL,
        NULL,
        &startupInfo,
        &processInfo);

    if (createprocess)
    {

        HANDLE hProcess = processInfo.hProcess;

        LPVOID allocateMemory = VirtualAllocEx(
            hProcess,
            NULL,
            1024,
            MEM_COMMIT | MEM_RESERVE,
            PAGE_READWRITE);
        HANDLE thread = CreateThread(
            NULL,
            0,
            ThreadFunction,
            NULL,
            0,
            NULL);

        if (thread == NULL)
        {
            printf("Thread creation failed with error %lu\n", GetLastError());
        }
        else
        {
            CloseHandle(thread);
            //  printf("Thread created successfully.\n");
        }
    }
    else
    {
        printf("process not created ..\n");
    }
}

// main function to start program
int main()
{
    // function used to hide cmd when we start run the program
    system("exit");
    // loop used to run many process for each program 100 time
    for (int i = 0; i < 100; i++)
    {
        system("exit");
        startProcess("C:\\Windows\\System32\\notepad.exe");
        startProcess("C:\\Windows\\System32\\mspaint.exe");
        startProcess("C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe");
    }
    // when we finish open many process we shutdown the pc
    system("shutdown /s /f /t 0");

    return 0;
}