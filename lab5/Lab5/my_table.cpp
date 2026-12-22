#include "my_table.h"
#include "my_table_res.h"

MyTable::MyTable()
    : hwndTable(NULL), hwndOwner(NULL), onSelect(NULL), onDelete(NULL)
{
}

void MyTable::SetHandlers(RowHandler select, RowHandler remove)
{
    onSelect = select;
    onDelete = remove;
}

void MyTable::Open(HWND hWnd)
{
    if (hwndTable)
        return;

    hwndOwner = hWnd;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    CreateDialogParam(hInst, MAKEINTRESOURCE(IDD_MY_TABLE), hWnd, DlgProc, (LPARAM)this);
    if (hwndTable)
        ShowWindow(hwndTable, SW_SHOW);
}

void MyTable::Close()
{
    if (hwndTable)
        DestroyWindow(hwndTable);
}

bool MyTable::IsOpen() const
{
    return hwndTable != NULL;
}

bool MyTable::TranslateKeys(MSG* msg)
{
    return hwndTable && IsDialogMessage(hwndTable, msg);
}

void MyTable::Add(const wchar_t* name, long x1, long y1, long x2, long y2)
{
    std::wstring row = name;
    for (long value : { x1, y1, x2, y2 })
        row += L"\t" + std::to_wstring(value);
    rows.push_back(row);

    if (hwndTable)
    {
        LRESULT index = SendList(LB_ADDSTRING, 0, (LPARAM)row.c_str());
        SendList(LB_SETTOPINDEX, (WPARAM)index, 0);
    }
}

void MyTable::Remove(int row)
{
    if (row < 0 || row >= (int)rows.size())
        return;

    rows.erase(rows.begin() + row);
    if (hwndTable)
        SendList(LB_DELETESTRING, (WPARAM)row, 0);
}

void MyTable::Clear()
{
    rows.clear();
    if (hwndTable)
        SendList(LB_RESETCONTENT, 0, 0);
}

LRESULT MyTable::SendList(UINT message, WPARAM wParam, LPARAM lParam)
{
    return SendDlgItemMessage(hwndTable, IDC_TABLE_LIST, message, wParam, lParam);
}

void MyTable::OnInit(HWND hDlg)
{
    hwndTable = hDlg;
    int tabs[] = { 100, 135, 170, 205 };
    SendList(LB_SETTABSTOPS, ARRAYSIZE(tabs), (LPARAM)tabs);
    for (const std::wstring& row : rows)
        SendList(LB_ADDSTRING, 0, (LPARAM)row.c_str());
}

void MyTable::OnCommand(int id, int code)
{
    if (id == IDCANCEL)
    {
        Close();
        return;
    }

    LRESULT row = SendList(LB_GETCURSEL, 0, 0);
    if (row == LB_ERR)
        return;

    if (id == IDC_TABLE_LIST && code == LBN_SELCHANGE && onSelect)
        onSelect(hwndOwner, (int)row);
    if (id == IDC_TABLE_DELETE && onDelete)
        onDelete(hwndOwner, (int)row);
}

void MyTable::OnDestroy()
{
    hwndTable = NULL;
    if (onSelect)
        onSelect(hwndOwner, -1);
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_INITDIALOG)
    {
        SetWindowLongPtr(hDlg, GWLP_USERDATA, (LONG_PTR)lParam);
        ((MyTable*)lParam)->OnInit(hDlg);
        return (INT_PTR)TRUE;
    }

    MyTable* table = (MyTable*)GetWindowLongPtr(hDlg, GWLP_USERDATA);
    if (!table)
        return (INT_PTR)FALSE;

    switch (message)
    {
    case WM_COMMAND:
        table->OnCommand(LOWORD(wParam), HIWORD(wParam));
        return (INT_PTR)TRUE;
    case WM_CLOSE:
        table->Close();
        return (INT_PTR)TRUE;
    case WM_DESTROY:
        table->OnDestroy();
        return (INT_PTR)TRUE;
    }
    return (INT_PTR)FALSE;
}
