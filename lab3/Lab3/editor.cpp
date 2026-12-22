#include "editor.h"
#include "shape.h"

Shape* ShapeEditor::pcshape[MY_SHAPE_ARRAY_SIZE] = {};
int ShapeEditor::shapeCount = 0;

ShapeEditor::ShapeEditor()
    : dragging(false), traced(false), xstart(0), ystart(0), xend(0), yend(0)
{
}

void ShapeEditor::ReadCursor(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
    ReadCursor(hWnd);
    xstart = xend;
    ystart = yend;
    dragging = true;
    traced = false;
    SetCapture(hWnd);
}

void ShapeEditor::OnMouseMove(HWND hWnd)
{
    if (!dragging)
        return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HGDIOBJ hPenOld = SelectObject(hdc, hPen);
    HGDIOBJ hBrushOld = SelectObject(hdc, GetStockObject(NULL_BRUSH));

    if (traced)
        Trace(hdc);
    ReadCursor(hWnd);
    Trace(hdc);
    traced = true;

    SelectObject(hdc, hBrushOld);
    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void ShapeEditor::OnLBup(HWND hWnd)
{
    if (!dragging)
        return;

    dragging = false;
    ReleaseCapture();
    ReadCursor(hWnd);
    InvalidateRect(hWnd, NULL, TRUE);

    if (shapeCount < MY_SHAPE_ARRAY_SIZE)
        pcshape[shapeCount++] = CreateShape();
    else
        MessageBox(hWnd, L"Масив об'єктів заповнено.", L"Lab3", MB_OK | MB_ICONWARNING);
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

void ShapeEditor::DeleteAllShapes()
{
    for (int i = 0; i < shapeCount; i++)
    {
        delete pcshape[i];
        pcshape[i] = NULL;
    }
    shapeCount = 0;
}

void PointEditor::Trace(HDC)
{
}

Shape* PointEditor::CreateShape()
{
    Shape* s = new PointShape;
    s->Set(xend, yend, xend, yend);
    return s;
}

const wchar_t* PointEditor::Title()
{
    return L"Lab3 - режим вводу: крапка";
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

const wchar_t* LineEditor::Title()
{
    return L"Lab3 - режим вводу: лінія";
}

void RectEditor::Trace(HDC hdc)
{
    Rectangle(hdc, 2 * xstart - xend, 2 * ystart - yend, xend, yend);
}

Shape* RectEditor::CreateShape()
{
    Shape* s = new RectShape;
    s->Set(2 * xstart - xend, 2 * ystart - yend, xend, yend);
    return s;
}

const wchar_t* RectEditor::Title()
{
    return L"Lab3 - режим вводу: прямокутник";
}

void EllipseEditor::Trace(HDC hdc)
{
    Ellipse(hdc, xstart, ystart, xend, yend);
}

Shape* EllipseEditor::CreateShape()
{
    Shape* s = new EllipseShape;
    s->Set(xstart, ystart, xend, yend);
    return s;
}

const wchar_t* EllipseEditor::Title()
{
    return L"Lab3 - режим вводу: еліпс";
}
