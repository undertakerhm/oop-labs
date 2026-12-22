#include "point_shape.h"

void PointShape::Show(HDC hdc, bool trace)
{
    if (trace)
        return;

    for (long dx = -1; dx <= 1; dx++)
        for (long dy = -1; dy <= 1; dy++)
            SetPixel(hdc, xs2 + dx, ys2 + dy, RGB(0, 0, 0));
}

Shape* PointShape::Clone() const
{
    return new PointShape(*this);
}

const wchar_t* PointShape::Name() const
{
    return L"Крапка";
}
