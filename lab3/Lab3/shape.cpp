#include "shape.h"

Shape::Shape() : xs1(0), ys1(0), xs2(0), ys2(0)
{
}

Shape::~Shape()
{
}

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void PointShape::Show(HDC hdc)
{
    for (long dx = -1; dx <= 1; dx++)
        for (long dy = -1; dy <= 1; dy++)
            SetPixel(hdc, xs1 + dx, ys1 + dy, RGB(0, 0, 0));
}

void LineShape::Show(HDC hdc)
{
    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);
}

void RectShape::Show(HDC hdc)
{
    HGDIOBJ hBrushOld = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hBrushOld);
}

void EllipseShape::Show(HDC hdc)
{
    HBRUSH hBrush = CreateSolidBrush(RGB(255, 128, 0));
    HGDIOBJ hBrushOld = SelectObject(hdc, hBrush);
    Ellipse(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hBrush);
}
