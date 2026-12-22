#include "cube_shape.h"

void CubeShape::Input(long x1, long y1, long x2, long y2)
{
    const long side = max(max(x2 - x1, x1 - x2), max(y2 - y1, y1 - y2));
    const long left = (x2 < x1) ? x1 - side : x1;
    const long top = (y2 < y1) ? y1 - side : y1;
    Set(left, top, left + side, top + side);
}

void CubeShape::Show(HDC hdc, bool trace)
{
    const long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    const long d = (x2 - x1) / 2;

    RectShape::Show(hdc, trace);
    Set(x1 + d, y1 - d, x2 + d, y2 - d);
    RectShape::Show(hdc, trace);

    ShowEdge(hdc, trace, x1, y1, d);
    ShowEdge(hdc, trace, x2 - 1, y1, d);
    ShowEdge(hdc, trace, x1, y2 - 1, d);
    ShowEdge(hdc, trace, x2 - 1, y2 - 1, d);
    Set(x1, y1, x2, y2);
}

void CubeShape::ShowEdge(HDC hdc, bool trace, long x, long y, long d)
{
    Set(x, y, x + d, y - d);
    LineShape::Show(hdc, trace);
}

Shape* CubeShape::Clone() const
{
    return new CubeShape(*this);
}

const wchar_t* CubeShape::Name() const
{
    return L"Каркас куба";
}
