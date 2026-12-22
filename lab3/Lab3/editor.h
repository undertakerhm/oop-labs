#pragma once
#include "framework.h"

#define MY_SHAPE_ARRAY_SIZE 123

class Shape;

class Editor
{
public:
    virtual ~Editor() {}
    virtual void OnLBdown(HWND hWnd) = 0;
    virtual void OnLBup(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};

class ShapeEditor : public Editor
{
private:
    static Shape* pcshape[MY_SHAPE_ARRAY_SIZE];
    static int shapeCount;
    bool dragging;
    bool traced;
    void ReadCursor(HWND hWnd);
protected:
    long xstart, ystart, xend, yend;
    virtual void Trace(HDC hdc) = 0;
    virtual Shape* CreateShape() = 0;
public:
    ShapeEditor();
    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
    virtual const wchar_t* Title() = 0;
    static void DeleteAllShapes();
};

class PointEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
public:
    const wchar_t* Title() override;
};

class LineEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
public:
    const wchar_t* Title() override;
};

class RectEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
public:
    const wchar_t* Title() override;
};

class EllipseEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
public:
    const wchar_t* Title() override;
};
