#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <string>
#include <vector>

#include "EditHistory.h"
#include "TableData.h"

class MyTableClass
{
public:
    static const UINT ChangedMessage = WM_APP + 1;

    MyTableClass() = default;
    ~MyTableClass();
    MyTableClass(const MyTableClass&) = delete;
    MyTableClass& operator=(const MyTableClass&) = delete;

    void Create(HWND ownerWindow);

    bool Load(const std::wstring& fileName);
    bool Save(const std::wstring& fileName);
    bool IsLoaded() const;
    bool IsModified() const;

    bool CanUndo() const;
    void Undo();
    void CommitEdit();
    void CancelEdit();

    void OnPaint();
    void OnSize();
    void OnVScroll(WPARAM wParam);
    void OnHScroll(WPARAM wParam);
    void OnMouseWheel(WPARAM wParam);
    void OnLButtonDown(int x, int y);
    void OnSetFocus();

private:
    HWND owner = nullptr;
    HWND editor = nullptr;
    HFONT font = nullptr;
    WNDPROC defaultEditorProc = nullptr;

    TableData data;
    EditHistory history;

    std::vector<int> columnWidths;
    std::vector<int> columnLefts;
    int rowHeight = 0;
    int numberWidth = 0;
    int topRow = 0;
    int scrollX = 0;
    int wheelDelta = 0;
    int editRow = 0;
    int editColumn = 0;

    void MeasureAll();
    void MeasureColumn(HDC dc, int column);
    void UpdateColumnLefts();
    void UpdateAfterChange(int row, int column);

    SIZE ViewSize() const;
    int VisibleRowCount() const;
    void UpdateScrollBars();
    void ScrollTo(int newTopRow, int newScrollX);
    void EnsureVisible(int row, int column);
    int ScrollPosition(int bar, WPARAM wParam, int current, int line) const;

    RECT CellRect(int row, int column) const;
    bool HitTest(int x, int y, int& row, int& column) const;
    void BeginEdit(int row, int column);
    void CloseEditor();

    void Draw(HDC dc, const RECT& client) const;
    void DrawCell(HDC dc, const RECT& cell, const std::wstring& text,
                  UINT align, COLORREF background) const;

    static LRESULT CALLBACK EditorProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam);
};
