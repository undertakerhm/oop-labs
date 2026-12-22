#pragma once
#include "shape.h"

class RectShape : public virtual Shape
{
public:
    void Input(long x1, long y1, long x2, long y2) override;
    void Show(HDC hdc, bool trace) override;
    Shape* Clone() const override;
    const wchar_t* Name() const override;
};
