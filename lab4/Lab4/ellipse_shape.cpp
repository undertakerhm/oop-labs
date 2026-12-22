#include "ellipse_shape.h"

void EllipseShape::Show(HDC hdc, bool trace)
{
    HGDIOBJ hBrush = trace ? GetStockObject(NULL_BRUSH) : CreateSolidBrush(RGB(255, 128, 0));
    HGDIOBJ hBrushOld = SelectObject(hdc, hBrush);
    Ellipse(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hBrushOld);
    if (!trace)
        DeleteObject(hBrush);
}

Shape* EllipseShape::Clone() const
{
    return new EllipseShape(*this);
}

const wchar_t* EllipseShape::Name() const
{
    return L"Еліпс";
}
