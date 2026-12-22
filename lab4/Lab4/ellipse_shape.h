#pragma once
#include "shape.h"

class EllipseShape : public virtual Shape
{
public:
    void Show(HDC hdc, bool trace) override;
    Shape* Clone() const override;
    const wchar_t* Name() const override;
};
