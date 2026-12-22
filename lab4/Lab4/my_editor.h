#pragma once
#include "framework.h"

class Shape;

class MyEditor
{
private:
    Shape** pshape;
    int shapeCount;
    Shape* current;
    long xstart, ystart;
    bool dragging;
    bool traced;
    void InputCurrent(HWND hWnd);
public:
    MyEditor(void);
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;
    void Start(Shape* shape);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};
