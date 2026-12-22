#pragma once
#include "line_shape.h"
#include "rect_shape.h"

class CubeShape : public LineShape, public RectShape
{
private:
    void ShowEdge(HDC hdc, bool trace, long x, long y, long d);
public:
    void Input(long x1, long y1, long x2, long y2) override;
    void Show(HDC hdc, bool trace) override;
    Shape* Clone() const override;
    const wchar_t* Name() const override;
};
