#include "line_oo_shape.h"

static const long RADIUS = 8;

void LineOOShape::Show(HDC hdc, bool trace)
{
    const long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;

    LineShape::Show(hdc, trace);
    Set(x1 - RADIUS, y1 - RADIUS, x1 + RADIUS, y1 + RADIUS);
    EllipseShape::Show(hdc, trace);
    Set(x2 - RADIUS, y2 - RADIUS, x2 + RADIUS, y2 + RADIUS);
    EllipseShape::Show(hdc, trace);
    Set(x1, y1, x2, y2);
}

Shape* LineOOShape::Clone() const
{
    return new LineOOShape(*this);
}

const wchar_t* LineOOShape::Name() const
{
    return L"Лінія з кружечками";
}
