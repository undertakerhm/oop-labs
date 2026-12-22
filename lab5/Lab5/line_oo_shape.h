#pragma once
#include "line_shape.h"
#include "ellipse_shape.h"

class LineOOShape : public LineShape, public EllipseShape
{
public:
    void Show(HDC hdc, bool trace) override;
    Shape* Clone() const override;
    const wchar_t* Name() const override;
};
