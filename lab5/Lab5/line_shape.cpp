#include "line_shape.h"

void LineShape::Show(HDC hdc, bool trace)
{
    UNREFERENCED_PARAMETER(trace);
    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);
}

Shape* LineShape::Clone() const
{
    return new LineShape(*this);
}

const wchar_t* LineShape::Name() const
{
    return L"Лінія";
}
