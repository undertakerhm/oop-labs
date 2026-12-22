#pragma once
#include "framework.h"

class Shape
{
protected:
    long xs1, ys1, xs2, ys2;
public:
    Shape();
    virtual ~Shape();
    void Set(long x1, long y1, long x2, long y2);
    void Get(long& x1, long& y1, long& x2, long& y2) const;
    virtual void Input(long x1, long y1, long x2, long y2);
    virtual void Show(HDC hdc, bool trace) = 0;
    virtual Shape* Clone() const = 0;
    virtual const wchar_t* Name() const = 0;
};
