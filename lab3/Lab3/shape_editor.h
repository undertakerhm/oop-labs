#pragma once
#include "framework.h"

class ShapeEditor;

class ShapeObjectsEditor
{
private:
    ShapeEditor* pse;
    void ChangeEditor(HWND hWnd, ShapeEditor* next);
public:
    ShapeObjectsEditor(void);
    ~ShapeObjectsEditor();
    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};
