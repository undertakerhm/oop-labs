#include "framework.h"
#include "Lab1.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"

static const wchar_t szWindowClass[] = L"Lab1MainWindow";
static const wchar_t szTitle[] = L"Лабораторна робота 1 - Плескач А.О., ІМ-53";
static wchar_t resultText[128] = L"Оберіть у меню пункт Робота1 або Робота2.";

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void MyWork1(HWND hWnd);
void MyWork2(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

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

ATOM MyRegisterClass(HINSTANCE hInstance)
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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB1);
    wcex.lpszClassName = szWindowClass;
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 640, 360, nullptr, nullptr, hInstance, nullptr);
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
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_WORK1:
            MyWork1(hWnd);
            break;
        case IDM_WORK2:
            MyWork2(hWnd);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, 20, 20, resultText, lstrlen(resultText));
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

void MyWork1(HWND hWnd)
{
    int step = 1;
    int answer = 0;

    while (step != 0)
    {
        if (step == 1)
        {
            answer = Func_MOD1(hWnd);
            step = (answer == 1) ? 2 : 0;
        }
        else
        {
            answer = Func_MOD2(hWnd);
            step = (answer == -1) ? 1 : 0;
        }
    }

    if (answer == 1)
        lstrcpy(resultText, L"Робота1: обидва кроки пройдено, натиснуто [Так].");
    else
        lstrcpy(resultText, L"Робота1: роботу майстра скасовано.");
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyWork2(HWND hWnd)
{
    wchar_t group[32];
    if (Func_MOD3(hWnd, group, (int)ARRAYSIZE(group)) == 0)
        return;

    wsprintf(resultText, L"Робота2: обрано групу %s", group);
    InvalidateRect(hWnd, nullptr, TRUE);
}
