#pragma once
#include "framework.h"

#define MY_SHAPE_ARRAY_SIZE 122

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
protected:
    static Shape* pcshape[MY_SHAPE_ARRAY_SIZE];
    static int shapeCount;
    long xstart, ystart, xend, yend;
    bool dragging;
    bool traced;

    static POINT CursorInClient(HWND hWnd);
    virtual void Trace(HDC hdc) = 0;
    virtual Shape* CreateShape() = 0;
    virtual UINT MenuItemId() = 0;
public:
    ShapeEditor();
    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
    virtual void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
    static void DeleteAllShapes();
};

class PointEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
    UINT MenuItemId() override;
};

class LineEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
    UINT MenuItemId() override;
};

class RectEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
    UINT MenuItemId() override;
};

class EllipseEditor : public ShapeEditor
{
protected:
    void Trace(HDC hdc) override;
    Shape* CreateShape() override;
    UINT MenuItemId() override;
};
