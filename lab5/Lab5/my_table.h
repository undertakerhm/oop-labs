#pragma once
#include "framework.h"
#include <string>
#include <vector>

class MyTable
{
public:
    typedef void (*RowHandler)(HWND hOwner, int row);
private:
    HWND hwndTable;
    HWND hwndOwner;
    std::vector<std::wstring> rows;
    RowHandler onSelect;
    RowHandler onDelete;
    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
    LRESULT SendList(UINT message, WPARAM wParam, LPARAM lParam);
    void OnInit(HWND hDlg);
    void OnCommand(int id, int code);
    void OnDestroy();
public:
    MyTable();
    void SetHandlers(RowHandler select, RowHandler remove);
    void Open(HWND hWnd);
    void Close();
    bool IsOpen() const;
    bool TranslateKeys(MSG* msg);
    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    void Remove(int row);
    void Clear();
};
