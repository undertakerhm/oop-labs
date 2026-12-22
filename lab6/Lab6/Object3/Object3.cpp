#include "framework.h"
#include "protocol.h"
#include "clipboard_text.h"
#include "vector_text.h"
#include "vector_view.h"
#include <algorithm>
#include <stdio.h>

static VectorView view;

static ATOM MyRegisterClass(HINSTANCE hInstance);
static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
static bool SortFromClipboard(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    if (FindWindow(OBJECT3_CLASS, NULL))
        return 0;

    MyRegisterClass(hInstance);
    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

static ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = {};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = OBJECT3_CLASS;
    return RegisterClassExW(&wcex);
}

static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    HWND hWnd = CreateWindowW(OBJECT3_CLASS, L"Object3 - очікування даних",
        WS_OVERLAPPEDWINDOW | WS_VSCROLL, CW_USEDEFAULT, 0, 600, 400,
        nullptr, nullptr, hInstance, nullptr);
    if (!hWnd)
        return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_LAB6_SORT:
        PostMessage((HWND)wParam, WM_LAB6_SORT_READY, SortFromClipboard(hWnd), 0);
        break;
    case WM_SIZE:
        view.OnSize(hWnd);
        break;
    case WM_VSCROLL:
        view.OnVScroll(hWnd, wParam);
        break;
    case WM_MOUSEWHEEL:
        view.OnMouseWheel(hWnd, wParam);
        break;
    case WM_PAINT:
        view.OnPaint(hWnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

static bool SortFromClipboard(HWND hWnd)
{
    std::string text;
    std::vector<double> items;
    if (!GetTextFromClipboard(hWnd, text) || !TextToVector(text, items))
        return false;

    std::sort(items.begin(), items.end());
    view.SetItems(hWnd, items);

    wchar_t title[128];
    swprintf_s(title, 128, L"Object3 - відсортований вектор: n = %d", (int)items.size());
    SetWindowText(hWnd, title);
    return true;
}
