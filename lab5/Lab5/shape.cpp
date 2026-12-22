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

void Shape::Get(long& x1, long& y1, long& x2, long& y2) const
{
    x1 = xs1;
    y1 = ys1;
    x2 = xs2;
    y2 = ys2;
}

void Shape::Input(long x1, long y1, long x2, long y2)
{
    Set(x1, y1, x2, y2);
}
