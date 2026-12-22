#include "framework.h"
#include "Lab4.h"
#include "my_editor.h"
#include "toolbar.h"
#include "point_shape.h"
#include "line_shape.h"
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "line_oo_shape.h"
#include "cube_shape.h"

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab4EditorWindow";
static const wchar_t szTitle[] = L"Lab4 - графічний редактор";
static MyEditor* ped = NULL;
static Toolbar toolbar;

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
void StartInput(HWND hWnd, int idCommand, Shape* shape);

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
    wcex.hCursor = LoadCursor(nullptr, IDC_CROSS);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB4);
    wcex.lpszClassName = szWindowClass;
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;
    HWND hWnd = CreateWindowW(szWindowClass, szTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 900, 600, nullptr, nullptr, hInstance, nullptr);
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
    case WM_CREATE:
        ped = new MyEditor;
        toolbar.OnCreate(hWnd);
        StartInput(hWnd, IDM_POINT, new PointShape);
        break;
    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;
    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;
    case WM_LBUTTONDOWN:
        if (ped)
            ped->OnLBdown(hWnd);
        break;
    case WM_LBUTTONUP:
        if (ped)
            ped->OnLBup(hWnd);
        break;
    case WM_MOUSEMOVE:
        if (ped)
            ped->OnMouseMove(hWnd);
        break;
    case WM_PAINT:
        if (!ped)
            return DefWindowProc(hWnd, message, wParam, lParam);
        ped->OnPaint(hWnd);
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_POINT:
            StartInput(hWnd, IDM_POINT, new PointShape);
            break;
        case IDM_LINE:
            StartInput(hWnd, IDM_LINE, new LineShape);
            break;
        case IDM_RECT:
            StartInput(hWnd, IDM_RECT, new RectShape);
            break;
        case IDM_ELLIPSE:
            StartInput(hWnd, IDM_ELLIPSE, new EllipseShape);
            break;
        case IDM_LINEOO:
            StartInput(hWnd, IDM_LINEOO, new LineOOShape);
            break;
        case IDM_CUBE:
            StartInput(hWnd, IDM_CUBE, new CubeShape);
            break;
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    case WM_DESTROY:
        delete ped;
        ped = NULL;
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

void StartInput(HWND hWnd, int idCommand, Shape* shape)
{
    wchar_t title[64];
    wsprintf(title, L"Lab4 - %s", shape->Name());
    SetWindowText(hWnd, title);
    toolbar.OnSelect(idCommand);
    ped->Start(shape);
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
