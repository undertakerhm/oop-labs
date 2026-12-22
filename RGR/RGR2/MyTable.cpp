#include "MyTable.h"

#include <algorithm>
#include <utility>

static const int CellPadding = 4;
static const int MinColumnWidth = 40;
static const int MaxColumnWidth = 500;
static const int HorizontalStep = 30;

static const COLORREF HeaderColor = RGB(221, 232, 245);
static const COLORREF NumberColor = RGB(240, 240, 240);
static const COLORREF CellColor = RGB(255, 255, 255);
static const COLORREF GridColor = RGB(150, 150, 150);

MyTableClass::~MyTableClass()
{
    if (font)
        DeleteObject(font);
}

void MyTableClass::Create(HWND ownerWindow)
{
    owner = ownerWindow;

    NONCLIENTMETRICSW metrics = {};
    metrics.cbSize = sizeof(metrics);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, metrics.cbSize, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);

    MeasureAll();
    UpdateScrollBars();
}

bool MyTableClass::Load(const std::wstring& fileName)
{
    TableData loaded;
    if (!loaded.Load(fileName))
        return false;

    CancelEdit();
    data = std::move(loaded);
    history.Clear();
    topRow = 0;
    scrollX = 0;

    MeasureAll();
    UpdateScrollBars();
    InvalidateRect(owner, nullptr, FALSE);
    return true;
}

bool MyTableClass::Save(const std::wstring& fileName)
{
    CommitEdit();
    if (!data.Save(fileName))
        return false;

    history.MarkSaved();
    return true;
}

bool MyTableClass::IsLoaded() const
{
    return data.RowCount() > 0;
}

bool MyTableClass::IsModified() const
{
    return !history.IsSaved();
}

bool MyTableClass::CanUndo() const
{
    return editor != nullptr || !history.IsEmpty();
}

void MyTableClass::Undo()
{
    if (editor)
    {
        SendMessageW(editor, EM_UNDO, 0, 0);
        return;
    }
    if (history.IsEmpty())
        return;

    CellChange change = history.Pop();
    data.SetCell(change.row, change.column, change.oldText);
    UpdateAfterChange(change.row, change.column);
    EnsureVisible(change.row, change.column);
}

void MyTableClass::CommitEdit()
{
    if (!editor)
        return;

    std::wstring text(GetWindowTextLengthW(editor) + 1, L'\0');
    int length = GetWindowTextW(editor, &text[0], static_cast<int>(text.size()));
    text.resize(length);
    for (wchar_t& symbol : text)
        if (symbol == L'\t' || symbol == L'\r' || symbol == L'\n')
            symbol = L' ';

    CloseEditor();

    const std::wstring oldText = data.GetCell(editRow, editColumn);
    if (text == oldText)
        return;

    history.Push({ editRow, editColumn, oldText });
    data.SetCell(editRow, editColumn, text);
    UpdateAfterChange(editRow, editColumn);
}

void MyTableClass::CancelEdit()
{
    if (editor)
        CloseEditor();
}

void MyTableClass::OnPaint()
{
    PAINTSTRUCT paint;
    HDC windowDc = BeginPaint(owner, &paint);

    RECT client;
    GetClientRect(owner, &client);
    HDC memoryDc = CreateCompatibleDC(windowDc);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDc, client.right, client.bottom);
    HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);

    Draw(memoryDc, client);
    BitBlt(windowDc, 0, 0, client.right, client.bottom, memoryDc, 0, 0, SRCCOPY);

    SelectObject(memoryDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);
    EndPaint(owner, &paint);
}

void MyTableClass::OnSize()
{
    CommitEdit();
    UpdateScrollBars();
    InvalidateRect(owner, nullptr, FALSE);
}

void MyTableClass::OnVScroll(WPARAM wParam)
{
    CommitEdit();
    ScrollTo(ScrollPosition(SB_VERT, wParam, topRow, 1), scrollX);
}

void MyTableClass::OnHScroll(WPARAM wParam)
{
    CommitEdit();
    ScrollTo(topRow, ScrollPosition(SB_HORZ, wParam, scrollX, HorizontalStep));
}

void MyTableClass::OnMouseWheel(WPARAM wParam)
{
    UINT linesPerNotch = 3;
    SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &linesPerNotch, 0);
    int rowsPerNotch = linesPerNotch == WHEEL_PAGESCROLL
        ? VisibleRowCount()
        : static_cast<int>(linesPerNotch);

    wheelDelta += GET_WHEEL_DELTA_WPARAM(wParam);
    int notches = wheelDelta / WHEEL_DELTA;
    wheelDelta %= WHEEL_DELTA;
    if (notches == 0)
        return;

    CommitEdit();
    ScrollTo(topRow - notches * rowsPerNotch, scrollX);
}

void MyTableClass::OnLButtonDown(int x, int y)
{
    int row = 0;
    int column = 0;
    bool isCell = HitTest(x, y, row, column);

    CommitEdit();
    if (isCell)
        BeginEdit(row, column);
}

void MyTableClass::OnSetFocus()
{
    if (editor)
        SetFocus(editor);
}

void MyTableClass::MeasureAll()
{
    HDC dc = GetDC(owner);
    HGDIOBJ oldFont = SelectObject(dc, font);

    TEXTMETRICW metrics;
    GetTextMetricsW(dc, &metrics);
    rowHeight = metrics.tmHeight + 2 * CellPadding;

    std::wstring lastNumber = std::to_wstring(data.RowCount());
    SIZE size = {};
    GetTextExtentPoint32W(dc, lastNumber.c_str(),
                          static_cast<int>(lastNumber.size()), &size);
    numberWidth = size.cx + 4 * CellPadding;

    columnWidths.assign(data.ColumnCount(), MinColumnWidth);
    for (int column = 0; column < data.ColumnCount(); ++column)
        MeasureColumn(dc, column);
    UpdateColumnLefts();

    SelectObject(dc, oldFont);
    ReleaseDC(owner, dc);
}

void MyTableClass::MeasureColumn(HDC dc, int column)
{
    int width = MinColumnWidth;
    for (int row = 0; row < data.RowCount(); ++row)
    {
        const std::wstring& text = data.GetCell(row, column);
        SIZE size = {};
        GetTextExtentPoint32W(dc, text.c_str(), static_cast<int>(text.size()), &size);
        width = std::max(width, static_cast<int>(size.cx) + 3 * CellPadding);
    }
    columnWidths[column] = std::min(width, MaxColumnWidth);
}

void MyTableClass::UpdateColumnLefts()
{
    columnLefts.assign(1, 0);
    for (int width : columnWidths)
        columnLefts.push_back(columnLefts.back() + width);
}

void MyTableClass::UpdateAfterChange(int row, int column)
{
    HDC dc = GetDC(owner);
    HGDIOBJ oldFont = SelectObject(dc, font);
    MeasureColumn(dc, column);
    SelectObject(dc, oldFont);
    ReleaseDC(owner, dc);

    UpdateColumnLefts();
    UpdateScrollBars();
    InvalidateRect(owner, nullptr, FALSE);
    SendMessageW(owner, ChangedMessage, row, column);
}

SIZE MyTableClass::ViewSize() const
{
    RECT client;
    GetClientRect(owner, &client);

    SIZE view;
    view.cx = std::max(1, static_cast<int>(client.right) - numberWidth);
    view.cy = std::max(1, static_cast<int>(client.bottom) - rowHeight);
    return view;
}

int MyTableClass::VisibleRowCount() const
{
    return std::max(1, static_cast<int>(ViewSize().cy) / rowHeight);
}

void MyTableClass::UpdateScrollBars()
{
    int bodyRows = std::max(0, data.RowCount() - 1);
    int tableWidth = columnLefts.back();
    int pageRows = VisibleRowCount();
    int pageWidth = ViewSize().cx;

    topRow = std::max(0, std::min(topRow, bodyRows - pageRows));
    scrollX = std::max(0, std::min(scrollX, tableWidth - pageWidth));

    SCROLLINFO info = {};
    info.cbSize = sizeof(info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS | SIF_DISABLENOSCROLL;

    info.nMax = std::max(0, bodyRows - 1);
    info.nPage = pageRows;
    info.nPos = topRow;
    SetScrollInfo(owner, SB_VERT, &info, TRUE);

    info.nMax = std::max(0, tableWidth - 1);
    info.nPage = pageWidth;
    info.nPos = scrollX;
    SetScrollInfo(owner, SB_HORZ, &info, TRUE);
}

void MyTableClass::ScrollTo(int newTopRow, int newScrollX)
{
    int oldTopRow = topRow;
    int oldScrollX = scrollX;

    topRow = newTopRow;
    scrollX = newScrollX;
    UpdateScrollBars();

    if (topRow != oldTopRow || scrollX != oldScrollX)
        InvalidateRect(owner, nullptr, FALSE);
}

void MyTableClass::EnsureVisible(int row, int column)
{
    int newTopRow = topRow;
    if (row > 0)
    {
        int bodyRow = row - 1;
        int lastTopRow = bodyRow - VisibleRowCount() + 1;
        newTopRow = std::min(std::max(topRow, lastTopRow), bodyRow);
    }

    int left = columnLefts[column];
    int lastScrollX = columnLefts[column + 1] - ViewSize().cx;
    int newScrollX = std::min(std::max(scrollX, lastScrollX), left);

    ScrollTo(newTopRow, newScrollX);
}

int MyTableClass::ScrollPosition(int bar, WPARAM wParam, int current, int line) const
{
    SCROLLINFO info = {};
    info.cbSize = sizeof(info);
    info.fMask = SIF_ALL;
    GetScrollInfo(owner, bar, &info);
    int page = static_cast<int>(info.nPage);

    switch (LOWORD(wParam))
    {
    case SB_LINEUP:
        return current - line;
    case SB_LINEDOWN:
        return current + line;
    case SB_PAGEUP:
        return current - page;
    case SB_PAGEDOWN:
        return current + page;
    case SB_THUMBTRACK:
    case SB_THUMBPOSITION:
        return info.nTrackPos;
    case SB_TOP:
        return info.nMin;
    case SB_BOTTOM:
        return info.nMax;
    default:
        return current;
    }
}

RECT MyTableClass::CellRect(int row, int column) const
{
    RECT cell;
    cell.left = numberWidth + columnLefts[column] - scrollX;
    cell.right = numberWidth + columnLefts[column + 1] - scrollX;
    cell.top = row == 0 ? 0 : (row - topRow) * rowHeight;
    cell.bottom = cell.top + rowHeight;
    return cell;
}

bool MyTableClass::HitTest(int x, int y, int& row, int& column) const
{
    if (!IsLoaded() || x < numberWidth || y < 0)
        return false;

    int position = x - numberWidth + scrollX;
    if (position >= columnLefts.back())
        return false;

    row = y < rowHeight ? 0 : topRow + y / rowHeight;
    if (row >= data.RowCount())
        return false;

    auto next = std::upper_bound(columnLefts.begin(), columnLefts.end(), position);
    column = static_cast<int>(next - columnLefts.begin()) - 1;
    return true;
}

void MyTableClass::BeginEdit(int row, int column)
{
    EnsureVisible(row, column);
    editRow = row;
    editColumn = column;

    RECT cell = CellRect(row, column);
    int right = std::min(static_cast<int>(cell.right),
                         numberWidth + static_cast<int>(ViewSize().cx));
    HINSTANCE instance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(owner, GWLP_HINSTANCE));

    editor = CreateWindowExW(0, L"EDIT", data.GetCell(row, column).c_str(),
                             WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                             cell.left, cell.top, right - cell.left + 1,
                             rowHeight + 1, owner, nullptr, instance, nullptr);
    if (!editor)
        return;

    SetWindowLongPtrW(editor, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    defaultEditorProc = reinterpret_cast<WNDPROC>(
        SetWindowLongPtrW(editor, GWLP_WNDPROC,
                          reinterpret_cast<LONG_PTR>(EditorProc)));

    SendMessageW(editor, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    SendMessageW(editor, EM_SETSEL, 0, -1);
    SetFocus(editor);
}

void MyTableClass::CloseEditor()
{
    HWND window = editor;
    editor = nullptr;
    SetFocus(owner);
    DestroyWindow(window);
}

void MyTableClass::Draw(HDC dc, const RECT& client) const
{
    FillRect(dc, &client, GetSysColorBrush(COLOR_WINDOW));
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(0, 0, 0));

    if (!IsLoaded())
    {
        RECT area = client;
        DrawTextW(dc, L"Відкрийте файл таблиці: меню Файл - Відкрити...", -1,
                  &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, oldFont);
        return;
    }

    int lastRow = std::min(data.RowCount() - 1, topRow + VisibleRowCount() + 1);
    for (int column = 0; column < data.ColumnCount(); ++column)
    {
        RECT header = CellRect(0, column);
        if (header.right < numberWidth || header.left > client.right)
            continue;

        for (int row = topRow + 1; row <= lastRow; ++row)
            DrawCell(dc, CellRect(row, column), data.GetCell(row, column),
                     DT_LEFT, CellColor);
        DrawCell(dc, header, data.GetCell(0, column), DT_CENTER, HeaderColor);
    }

    RECT corner = { 0, 0, numberWidth, rowHeight };
    DrawCell(dc, corner, L"", DT_CENTER, HeaderColor);
    for (int row = topRow + 1; row <= lastRow; ++row)
    {
        RECT number = { 0, (row - topRow) * rowHeight,
                        numberWidth, (row - topRow + 1) * rowHeight };
        DrawCell(dc, number, std::to_wstring(row), DT_CENTER, NumberColor);
    }

    SelectObject(dc, oldFont);
}

void MyTableClass::DrawCell(HDC dc, const RECT& cell, const std::wstring& text,
                            UINT align, COLORREF background) const
{
    RECT frame = { cell.left, cell.top, cell.right + 1, cell.bottom + 1 };

    HBRUSH backgroundBrush = CreateSolidBrush(background);
    FillRect(dc, &frame, backgroundBrush);
    DeleteObject(backgroundBrush);

    HBRUSH gridBrush = CreateSolidBrush(GridColor);
    FrameRect(dc, &frame, gridBrush);
    DeleteObject(gridBrush);

    RECT area = { cell.left + CellPadding, cell.top,
                  cell.right - CellPadding, cell.bottom };
    DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &area,
              align | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
}

LRESULT CALLBACK MyTableClass::EditorProc(HWND window, UINT message,
                                          WPARAM wParam, LPARAM lParam)
{
    MyTableClass* table = reinterpret_cast<MyTableClass*>(
        GetWindowLongPtrW(window, GWLP_USERDATA));

    if (message == WM_KEYDOWN && wParam == VK_RETURN)
    {
        table->CommitEdit();
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_ESCAPE)
    {
        table->CancelEdit();
        return 0;
    }
    return CallWindowProcW(table->defaultEditorProc, window, message, wParam, lParam);
}
