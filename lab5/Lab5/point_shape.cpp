#include "point_shape.h"

void PointShape::Input(long x1, long y1, long x2, long y2)
{
    UNREFERENCED_PARAMETER(x1);
    UNREFERENCED_PARAMETER(y1);
    Set(x2, y2, x2, y2);
}

void PointShape::Show(HDC hdc, bool trace)
{
    if (trace)
        return;

    LOGPEN pen = {};
    GetObject(GetCurrentObject(hdc, OBJ_PEN), sizeof(pen), &pen);
    const long r = 1 + pen.lopnWidth.x / 2;
    for (long dx = -r; dx <= r; dx++)
        for (long dy = -r; dy <= r; dy++)
            SetPixel(hdc, xs2 + dx, ys2 + dy, pen.lopnColor);
}

Shape* PointShape::Clone() const
{
    return new PointShape(*this);
}

const wchar_t* PointShape::Name() const
{
    return L"Крапка";
}