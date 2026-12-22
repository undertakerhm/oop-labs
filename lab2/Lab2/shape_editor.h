#pragma once
#include "framework.h"

class ShapeEditor;

class ShapeObjectsEditor
{
private:
    ShapeEditor* pse;
    void ChangeEditor(ShapeEditor* next);
public:
    ShapeObjectsEditor(void);
    ~ShapeObjectsEditor();
    void StartPointEditor();
    void StartLineEditor();
    void StartRectEditor();
    void StartEllipseEditor();
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
};
