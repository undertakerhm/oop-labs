#include "editor.h"
#include "shape.h"
#include "resource.h"

static long Distance(long a, long b)
{
    return (a > b) ? a - b : b - a;
}

Shape* ShapeEditor::pcshape[MY_SHAPE_ARRAY_SIZE] = {};
int ShapeEditor::shapeCount = 0;

ShapeEditor::ShapeEditor()
    : xstart(0), ystart(0), xend(0), yend(0), dragging(false), traced(false)
{
}

POINT ShapeEditor::CursorInClient(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    return pt;
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
    POINT pt = CursorInClient(hWnd);
    xstart = xend = pt.x;
    ystart = yend = pt.y;
    dragging = true;
    traced = false;
    SetCapture(hWnd);
}

void ShapeEditor::OnMouseMove(HWND hWnd)
{
    if (!dragging)
        return;

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    if (traced)
        Trace(hdc);

    POINT pt = CursorInClient(hWnd);
    xend = pt.x;
    yend = pt.y;
    Trace(hdc);
    traced = true;

    SelectObject(hdc, hBrushOld);
    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void ShapeEditor::OnLBup(HWND hWnd)
{
    if (!dragging)
        return;

    dragging = false;
    ReleaseCapture();

    POINT pt = CursorInClient(hWnd);
    xend = pt.x;
    yend = pt.y;

    if (shapeCount >= MY_SHAPE_ARRAY_SIZE)
    {
        InvalidateRect(hWnd, NULL, TRUE);
        MessageBox(hWnd, L"Масив об'єктів заповнено, нову фігуру додати не можна.",
            L"Lab2", MB_OK | MB_ICONWARNING);
        return;
    }

    pcshape[shapeCount++] = CreateShape();
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < MY_SHAPE_ARRAY_SIZE; i++)
        if (pcshape[i])
            pcshape[i]->Show(hdc);
    EndPaint(hWnd, &ps);
}

void ShapeEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam)
{
    HMENU hSubMenu = GetSubMenu(GetMenu(hWnd), 1);
    if ((HMENU)wParam != hSubMenu)
        return;

    const UINT ids[] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE };
    for (UINT id : ids)
        CheckMenuItem(hSubMenu, id, MF_BYCOMMAND | MF_UNCHECKED);
    CheckMenuItem(hSubMenu, MenuItemId(), MF_BYCOMMAND | MF_CHECKED);
}

void ShapeEditor::DeleteAllShapes()
{
    for (int i = 0; i < MY_SHAPE_ARRAY_SIZE; i++)
    {
        delete pcshape[i];
        pcshape[i] = NULL;
    }
    shapeCount = 0;
}

void PointEditor::Trace(HDC hdc)
{
    UNREFERENCED_PARAMETER(hdc);
}

Shape* PointEditor::CreateShape()
{
    Shape* s = new PointShape;
    s->Set(xend, yend, xend, yend);
    return s;
}

UINT PointEditor::MenuItemId()
{
    return IDM_POINT;
}

void LineEditor::Trace(HDC hdc)
{
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);
}

Shape* LineEditor::CreateShape()
{
    Shape* s = new LineShape;
    s->Set(xstart, ystart, xend, yend);
    return s;
}

UINT LineEditor::MenuItemId()
{
    return IDM_LINE;
}

void RectEditor::Trace(HDC hdc)
{
    Rectangle(hdc, xstart, ystart, xend, yend);
}

Shape* RectEditor::CreateShape()
{
    Shape* s = new RectShape;
    s->Set(min(xstart, xend), min(ystart, yend),
        max(xstart, xend), max(ystart, yend));
    return s;
}

UINT RectEditor::MenuItemId()
{
    return IDM_RECT;
}

void EllipseEditor::Trace(HDC hdc)
{
    long rx = Distance(xend, xstart);
    long ry = Distance(yend, ystart);
    Ellipse(hdc, xstart - rx, ystart - ry, xstart + rx, ystart + ry);
}

Shape* EllipseEditor::CreateShape()
{
    long rx = Distance(xend, xstart);
    long ry = Distance(yend, ystart);
    Shape* s = new EllipseShape;
    s->Set(xstart - rx, ystart - ry, xstart + rx, ystart + ry);
    return s;
}

UINT EllipseEditor::MenuItemId()
{
    return IDM_ELLIPSE;
}
