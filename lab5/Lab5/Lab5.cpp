#include "framework.h"
#include "Lab5.h"
#include "my_editor.h"
#include "my_table.h"
#include "shape_file.h"
#include "toolbar.h"
#include "point_shape.h"
#include "line_shape.h"
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "line_oo_shape.h"
#include "cube_shape.h"
#include <commdlg.h>

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab5EditorWindow";
static const wchar_t szTitle[] = L"Lab5 - графічний редактор";
static const wchar_t OBJECTS_FILE[] = L"objects.txt";
static Toolbar toolbar;
static MyTable table;

ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
Shape* CreateShape(int idCommand);
Shape* CreateShapeByName(const wchar_t* name);
void SaveObjects(HWND hWnd, const wchar_t* path);
bool AskFileName(HWND hWnd, wchar_t* path, int size, bool save);
void AddToTable(const Shape* shape);
void ShowError(HWND hWnd, const wchar_t* text);
void OnCreate(HWND hWnd);
void OnDestroy();
void OnSelectType(HWND hWnd, int idCommand);
void OnLBup(HWND hWnd);
void OnOpenFile(HWND hWnd);
void OnSaveFileAs(HWND hWnd);
void OnTableSelect(HWND hWnd, int row);
void OnTableDelete(HWND hWnd, int row);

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
        if (table.TranslateKeys(&msg))
            continue;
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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB5);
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
        OnCreate(hWnd);
        break;
    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;
    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;
    case WM_LBUTTONDOWN:
        MyEditor::getInstance()->OnLBdown(hWnd);
        break;
    case WM_LBUTTONUP:
        OnLBup(hWnd);
        break;
    case WM_MOUSEMOVE:
        MyEditor::getInstance()->OnMouseMove(hWnd);
        break;
    case WM_PAINT:
        MyEditor::getInstance()->OnPaint(hWnd);
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_POINT:
        case IDM_LINE:
        case IDM_RECT:
        case IDM_ELLIPSE:
        case IDM_LINEOO:
        case IDM_CUBE:
            OnSelectType(hWnd, LOWORD(wParam));
            break;
        case IDM_TABLE:
            if (table.IsOpen())
                table.Close();
            else
                table.Open(hWnd);
            break;
        case IDM_OPEN:
            OnOpenFile(hWnd);
            break;
        case IDM_SAVEAS:
            OnSaveFileAs(hWnd);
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
        OnDestroy();
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

Shape* CreateShape(int idCommand)
{
    switch (idCommand)
    {
    case IDM_POINT:
        return new PointShape;
    case IDM_LINE:
        return new LineShape;
    case IDM_RECT:
        return new RectShape;
    case IDM_ELLIPSE:
        return new EllipseShape;
    case IDM_LINEOO:
        return new LineOOShape;
    case IDM_CUBE:
        return new CubeShape;
    }
    return NULL;
}

Shape* CreateShapeByName(const wchar_t* name)
{
    for (int id = IDM_POINT; Shape* shape = CreateShape(id); id++)
    {
        if (lstrcmp(shape->Name(), name) == 0)
            return shape;
        delete shape;
    }
    return NULL;
}

void OnCreate(HWND hWnd)
{
    toolbar.OnCreate(hWnd);
    table.SetHandlers(OnTableSelect, OnTableDelete);
    OnSelectType(hWnd, IDM_POINT);
}

void OnDestroy()
{
    table.Close();
    MyEditor::Destroy();
    PostQuitMessage(0);
}

void OnSelectType(HWND hWnd, int idCommand)
{
    Shape* shape = CreateShape(idCommand);
    wchar_t title[64];
    wsprintf(title, L"Lab5 - %s", shape->Name());
    SetWindowText(hWnd, title);
    toolbar.OnSelect(idCommand);
    MyEditor::getInstance()->Start(shape);
}

void AddToTable(const Shape* shape)
{
    long x1, y1, x2, y2;
    shape->Get(x1, y1, x2, y2);
    table.Add(shape->Name(), x1, y1, x2, y2);
}

void OnLBup(HWND hWnd)
{
    MyEditor* editor = MyEditor::getInstance();
    const Shape* shape = editor->OnLBup(hWnd);
    if (!shape)
        return;

    AddToTable(shape);
    if (editor->Count() == 1)
        SaveObjects(hWnd, OBJECTS_FILE);
    else if (!ShapeFile::Append(OBJECTS_FILE, *shape))
        ShowError(hWnd, L"Не вдалося записати об'єкт у файл.");
}

void SaveObjects(HWND hWnd, const wchar_t* path)
{
    if (!ShapeFile::Save(path, *MyEditor::getInstance()))
        ShowError(hWnd, L"Не вдалося зберегти файл.");
}

bool AskFileName(HWND hWnd, wchar_t* path, int size, bool save)
{
    OPENFILENAME ofn = {};
    path[0] = L'\0';
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Текстові файли (*.txt)\0*.txt\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = size;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = OFN_NOCHANGEDIR | (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    return (save ? GetSaveFileName(&ofn) : GetOpenFileName(&ofn)) != FALSE;
}

void OnOpenFile(HWND hWnd)
{
    wchar_t path[MAX_PATH];
    if (!AskFileName(hWnd, path, MAX_PATH, false))
        return;

    MyEditor* editor = MyEditor::getInstance();
    if (!ShapeFile::Load(path, *editor, CreateShapeByName))
    {
        ShowError(hWnd, L"У файлі не знайдено жодного об'єкта.");
        return;
    }

    table.Clear();
    for (int i = 0; i < editor->Count(); i++)
        AddToTable(editor->Get(i));
    SaveObjects(hWnd, OBJECTS_FILE);
    InvalidateRect(hWnd, NULL, TRUE);
}

void OnSaveFileAs(HWND hWnd)
{
    wchar_t path[MAX_PATH];
    if (AskFileName(hWnd, path, MAX_PATH, true))
        SaveObjects(hWnd, path);
}

void OnTableSelect(HWND hWnd, int row)
{
    MyEditor::getInstance()->Select(row);
    InvalidateRect(hWnd, NULL, TRUE);
}

void OnTableDelete(HWND hWnd, int row)
{
    MyEditor::getInstance()->Remove(row);
    table.Remove(row);
    SaveObjects(hWnd, OBJECTS_FILE);
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShowError(HWND hWnd, const wchar_t* text)
{
    MessageBox(hWnd, text, L"Lab5", MB_OK | MB_ICONWARNING);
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
