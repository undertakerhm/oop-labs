#include "my_editor.h"
#include "shape.h"

static const int MY_SHAPE_ARRAY_SIZE = 123;

MyEditor::MyEditor(void)
    : pshape(NULL), shapeCount(0), current(NULL),
      xstart(0), ystart(0), dragging(false), traced(false)
{
}

MyEditor::~MyEditor()
{
    for (int i = 0; i < shapeCount; i++)
        delete pshape[i];
    delete[] pshape;
    delete current;
}

void MyEditor::Start(Shape* shape)
{
    delete current;
    current = shape;
    dragging = false;
}

void MyEditor::InputCurrent(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    current->Input(xstart, ystart, pt.x, pt.y);
}

void MyEditor::OnLBdown(HWND hWnd)
{
    if (!current)
        return;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = pt.x;
    ystart = pt.y;
    dragging = true;
    traced = false;
    SetCapture(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd)
{
    if (!dragging)
        return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HGDIOBJ hPenOld = SelectObject(hdc, hPen);

    if (traced)
        current->Show(hdc, true);
    InputCurrent(hWnd);
    current->Show(hdc, true);
    traced = true;

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBup(HWND hWnd)
{
    if (!dragging)
        return;

    dragging = false;
    ReleaseCapture();
    InputCurrent(hWnd);
    InvalidateRect(hWnd, NULL, TRUE);

    if (shapeCount >= MY_SHAPE_ARRAY_SIZE)
    {
        MessageBox(hWnd, L"Масив об'єктів заповнено.", L"Lab4", MB_OK | MB_ICONWARNING);
        return;
    }

    if (!pshape)
        pshape = new Shape*[MY_SHAPE_ARRAY_SIZE]();
    pshape[shapeCount++] = current->Clone();
}

void MyEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < shapeCount; i++)
        pshape[i]->Show(hdc, false);
    EndPaint(hWnd, &ps);
}
