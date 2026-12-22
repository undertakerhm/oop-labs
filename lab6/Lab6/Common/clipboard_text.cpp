#include "clipboard_text.h"
#include <string.h>

static bool OpenClipboardWithRetry(HWND hWnd)
{
    for (int attempt = 0; attempt < 20; attempt++)
    {
        if (OpenClipboard(hWnd))
            return true;
        Sleep(25);
    }
    return false;
}

bool PutTextToClipboard(HWND hWnd, const std::string& text)
{
    HGLOBAL hMemory = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
    if (!hMemory)
        return false;

    void* buffer = GlobalLock(hMemory);
    if (buffer)
    {
        memcpy(buffer, text.c_str(), text.size() + 1);
        GlobalUnlock(hMemory);
    }

    bool ok = false;
    if (buffer && OpenClipboardWithRetry(hWnd))
    {
        EmptyClipboard();
        ok = SetClipboardData(CF_TEXT, hMemory) != NULL;
        CloseClipboard();
    }
    if (!ok)
        GlobalFree(hMemory);
    return ok;
}

bool GetTextFromClipboard(HWND hWnd, std::string& text)
{
    if (!IsClipboardFormatAvailable(CF_TEXT) || !OpenClipboardWithRetry(hWnd))
        return false;

    bool ok = false;
    HGLOBAL hMemory = GetClipboardData(CF_TEXT);
    const char* data = hMemory ? (const char*)GlobalLock(hMemory) : NULL;
    if (data)
    {
        text = data;
        GlobalUnlock(hMemory);
        ok = true;
    }
    CloseClipboard();
    return ok;
}
