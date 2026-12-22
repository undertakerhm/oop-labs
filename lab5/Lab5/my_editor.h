#pragma once
#include "framework.h"

class Shape;

class MyEditor
{
private:
    static MyEditor* p_instance;
    Shape** pshape;
    int shapeCount;
    int selected;
    Shape* current;
    long xstart, ystart;
    bool dragging;
    bool traced;
    MyEditor();
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;
    void InputCurrent(HWND hWnd);
public:
    static MyEditor* getInstance();
    static void Destroy();
    void Start(Shape* shape);
    bool Add(Shape* shape);
    void Remove(int index);
    void Clear();
    void Select(int index);
    int Count() const;
    const Shape* Get(int index) const;
    void OnLBdown(HWND hWnd);
    const Shape* OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};
