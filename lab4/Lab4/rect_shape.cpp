#include "rect_shape.h"

void RectShape::Input(long x1, long y1, long x2, long y2)
{
    Set(2 * x1 - x2, 2 * y1 - y2, x2, y2);
}

void RectShape::Show(HDC hdc, bool trace)
{
    UNREFERENCED_PARAMETER(trace);
    HGDIOBJ hBrushOld = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hBrushOld);
}

Shape* RectShape::Clone() const
{
    return new RectShape(*this);
}

const wchar_t* RectShape::Name() const
{
    return L"Прямокутник";
}
