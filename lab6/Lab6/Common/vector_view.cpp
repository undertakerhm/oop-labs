#include "vector_view.h"
#include <stdio.h>

static const int CELL_WIDTH = 110;
static const int CELL_HEIGHT = 22;
static const int MARGIN = 10;

VectorView::VectorView() : columns(1), topRow(0)
{
}

int VectorView::RowCount() const
{
    return ((int)items.size() + columns - 1) / columns;
}

void VectorView::SetItems(HWND hWnd, const std::vector<double>& newItems)
{
    items = newItems;
    topRow = 0;
    OnSize(hWnd);
}

void VectorView::OnSize(HWND hWnd)
{
    RECT rc;
    GetClientRect(hWnd, &rc);
    columns = (rc.right - 2 * MARGIN) / CELL_WIDTH;
    if (columns < 1)
        columns = 1;

    SCROLLINFO si = {};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_DISABLENOSCROLL;
    si.nMax = RowCount() > 0 ? RowCount() - 1 : 0;
    si.nPage = rc.bottom > 2 * MARGIN ? (rc.bottom - 2 * MARGIN) / CELL_HEIGHT : 0;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
    ScrollTo(hWnd, topRow);
}

void VectorView::ScrollTo(HWND hWnd, int row)
{
    SCROLLINFO si = {};
    si.cbSize = sizeof(si);
    si.fMask = SIF_POS;
    si.nPos = row;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
    topRow = GetScrollPos(hWnd, SB_VERT);
    InvalidateRect(hWnd, NULL, TRUE);
}

void VectorView::OnVScroll(HWND hWnd, WPARAM wParam)
{
    SCROLLINFO si = {};
    si.cbSize = sizeof(si);
    si.fMask = SIF_PAGE | SIF_TRACKPOS;
    GetScrollInfo(hWnd, SB_VERT, &si);

    switch (LOWORD(wParam))
    {
    case SB_LINEUP:
        ScrollTo(hWnd, topRow - 1);
        break;
    case SB_LINEDOWN:
        ScrollTo(hWnd, topRow + 1);
        break;
    case SB_PAGEUP:
        ScrollTo(hWnd, topRow - (int)si.nPage);
        break;
    case SB_PAGEDOWN:
        ScrollTo(hWnd, topRow + (int)si.nPage);
        break;
    case SB_THUMBTRACK:
        ScrollTo(hWnd, si.nTrackPos);
        break;
    }
}

void VectorView::OnMouseWheel(HWND hWnd, WPARAM wParam)
{
    ScrollTo(hWnd, topRow - 3 * GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA);
}

void VectorView::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    HGDIOBJ hFontOld = SelectObject(hdc, GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(hdc, TRANSPARENT);

    RECT rc;
    GetClientRect(hWnd, &rc);
    for (size_t i = (size_t)topRow * columns; i < items.size(); i++)
    {
        int row = (int)i / columns - topRow;
        int y = MARGIN + row * CELL_HEIGHT;
        if (y >= rc.bottom)
            break;

        wchar_t text[32];
        swprintf_s(text, 32, L"%.6g", items[i]);
        TextOut(hdc, MARGIN + ((int)i % columns) * CELL_WIDTH, y, text, lstrlen(text));
    }

    SelectObject(hdc, hFontOld);
    EndPaint(hWnd, &ps);
}
