#include "framework.h"
#include "protocol.h"
#include "clipboard_text.h"
#include "vector_generator.h"
#include "vector_text.h"
#include "vector_view.h"
#include <stdio.h>
#include <string.h>

static VectorView view;
static VectorParams params;
static HWND hWndManager = NULL;

static ATOM MyRegisterClass(HINSTANCE hInstance);
static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
static BOOL OnCopyData(HWND hWnd, HWND hWndSender, const COPYDATASTRUCT* cds);
static void OnGenerate(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    if (FindWindow(OBJECT2_CLASS, NULL))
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
    wcex.lpszClassName = OBJECT2_CLASS;
    return RegisterClassExW(&wcex);
}

static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    HWND hWnd = CreateWindowW(OBJECT2_CLASS, L"Object2 - очікування параметрів",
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
    case WM_COPYDATA:
        return OnCopyData(hWnd, (HWND)wParam, (const COPYDATASTRUCT*)lParam);
    case WM_LAB6_GENERATE:
        OnGenerate(hWnd);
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

static BOOL OnCopyData(HWND hWnd, HWND hWndSender, const COPYDATASTRUCT* cds)
{
    if (cds->dwData != COPY_PARAMS || cds->cbData != sizeof(VectorParams))
        return FALSE;

    VectorParams received;
    memcpy(&received, cds->lpData, sizeof(received));
    if (received.n < 1 || received.n > MAX_VECTOR_SIZE || received.minValue > received.maxValue)
        return FALSE;

    params = received;
    hWndManager = hWndSender;
    return PostMessage(hWnd, WM_LAB6_GENERATE, 0, 0);
}

static void OnGenerate(HWND hWnd)
{
    std::vector<double> items = GenerateVector(params);
    view.SetItems(hWnd, items);

    wchar_t title[128];
    swprintf_s(title, 128, L"Object2 - вектор: n = %d, Min = %g, Max = %g",
        params.n, params.minValue, params.maxValue);
    SetWindowText(hWnd, title);

    bool ok = PutTextToClipboard(hWnd, VectorToText(items));
    PostMessage(hWndManager, WM_LAB6_VECTOR_READY, ok, 0);
}
