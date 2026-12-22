#pragma once
#include "framework.h"
#include <vector>

class VectorView
{
private:
    std::vector<double> items;
    int columns;
    int topRow;
    int RowCount() const;
    void ScrollTo(HWND hWnd, int row);
public:
    VectorView();
    void SetItems(HWND hWnd, const std::vector<double>& newItems);
    void OnSize(HWND hWnd);
    void OnVScroll(HWND hWnd, WPARAM wParam);
    void OnMouseWheel(HWND hWnd, WPARAM wParam);
    void OnPaint(HWND hWnd);
};
