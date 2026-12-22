#include "toolbar.h"
#include "resource.h"
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

struct ToolInfo
{
    int id;
    const wchar_t* hint;
};

static const ToolInfo tools[] =
{
    { IDM_POINT, L"Крапка" },
    { IDM_LINE, L"Лінія" },
    { IDM_RECT, L"Прямокутник" },
    { IDM_ELLIPSE, L"Еліпс" },
    { IDM_LINEOO, L"Лінія з кружечками" },
    { IDM_CUBE, L"Каркас куба" }
};

static const int TOOL_COUNT = ARRAYSIZE(tools);

Toolbar::Toolbar() : hwndToolBar(NULL)
{
}

void Toolbar::OnCreate(HWND hWnd)
{
    InitCommonControls();

    TBBUTTON tbb[TOOL_COUNT];
    ZeroMemory(tbb, sizeof(tbb));
    for (int i = 0; i < TOOL_COUNT; i++)
    {
        tbb[i].iBitmap = i;
        tbb[i].idCommand = tools[i].id;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_CHECKGROUP;
    }

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    hwndToolBar = CreateToolbarEx(hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS |
        CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_TOOLBAR, TOOL_COUNT, hInst, IDB_TOOLBAR,
        tbb, TOOL_COUNT, 24, 24, 24, 24, sizeof(TBBUTTON));
}

void Toolbar::OnSize(HWND hWnd)
{
    if (!hwndToolBar)
        return;

    RECT rc, rw;
    GetClientRect(hWnd, &rc);
    GetWindowRect(hwndToolBar, &rw);
    MoveWindow(hwndToolBar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, TRUE);
}

void Toolbar::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(hWnd);
    UNREFERENCED_PARAMETER(wParam);

    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code != TTN_NEEDTEXT)
        return;

    LPTOOLTIPTEXT lpttt = (LPTOOLTIPTEXT)lParam;
    for (const ToolInfo& tool : tools)
        if (pnmh->idFrom == (UINT_PTR)tool.id)
            lstrcpyn(lpttt->szText, tool.hint, ARRAYSIZE(lpttt->szText));
}

void Toolbar::OnSelect(int idCommand)
{
    for (const ToolInfo& tool : tools)
        SendMessage(hwndToolBar, TB_CHECKBUTTON, tool.id, tool.id == idCommand);
}
