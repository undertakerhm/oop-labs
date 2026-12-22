#include "object_program.h"
#include <string>

ObjectProgram::ObjectProgram(const wchar_t* windowClass, const wchar_t* exe)
    : className(windowClass), exeName(exe)
{
}

HWND ObjectProgram::Find() const
{
    return FindWindow(className, NULL);
}

bool ObjectProgram::Launch() const
{
    wchar_t modulePath[MAX_PATH];
    DWORD length = GetModuleFileName(NULL, modulePath, MAX_PATH);
    if (length == 0 || length == MAX_PATH)
        return false;

    std::wstring path = modulePath;
    path = path.substr(0, path.find_last_of(L'\\') + 1) + exeName;

    STARTUPINFO si = {};
    PROCESS_INFORMATION pi = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNOACTIVATE;
    if (!CreateProcess(path.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
        return false;

    WaitForInputIdle(pi.hProcess, 5000);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

HWND ObjectProgram::Open() const
{
    HWND hWnd = Find();
    if (hWnd || !Launch())
        return hWnd;

    for (int attempt = 0; attempt < 100 && !hWnd; attempt++)
    {
        hWnd = Find();
        if (!hWnd)
            Sleep(50);
    }
    return hWnd;
}

void ObjectProgram::Close() const
{
    if (HWND hWnd = Find())
        PostMessage(hWnd, WM_CLOSE, 0, 0);
}
