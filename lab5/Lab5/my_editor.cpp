#include "my_editor.h"
#include "shape.h"

static const int MY_SHAPE_ARRAY_SIZE = 123;

MyEditor* MyEditor::p_instance = NULL;

MyEditor::MyEditor()
    : pshape(NULL), shapeCount(0), selected(-1), current(NULL),
      xstart(0), ystart(0), dragging(false), traced(false)
{
}

MyEditor::~MyEditor()
{
    Clear();
    delete[] pshape;
    delete current;
}

MyEditor* MyEditor::getInstance()
{
    if (!p_instance)
        p_instance = new MyEditor;
    return p_instance;
}

void MyEditor::Destroy()
{
    delete p_instance;
    p_instance = NULL;
}

bool MyEditor::Add(Shape* shape)
{
    if (shapeCount >= MY_SHAPE_ARRAY_SIZE)
    {
        delete shape;
        return false;
    }

    if (!pshape)
        pshape = new Shape*[MY_SHAPE_ARRAY_SIZE]();
    pshape[shapeCount++] = shape;
    return true;
}

void MyEditor::Remove(int index)
{
    if (index < 0 || index >= shapeCount)
        return;

    delete pshape[index];
    shapeCount--;
    for (int i = index; i < shapeCount; i++)
        pshape[i] = pshape[i + 1];
    pshape[shapeCount] = NULL;
    selected = -1;
}

void MyEditor::Clear()
{
    while (shapeCount > 0)
        Remove(shapeCount - 1);
}

void MyEditor::Select(int index)
{
    selected = index;
}

int MyEditor::Count() const
{
    return shapeCount;
}

const Shape* MyEditor::Get(int index) const
{
    return pshape[index];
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

const Shape* MyEditor::OnLBup(HWND hWnd)
{
    if (!dragging)
        return NULL;

    dragging = false;
    ReleaseCapture();
    InputCurrent(hWnd);
    InvalidateRect(hWnd, NULL, TRUE);

    if (Add(current->Clone()))
        return pshape[shapeCount - 1];

    MessageBox(hWnd, L"Масив об'єктів заповнено.", L"Lab5", MB_OK | MB_ICONWARNING);
    return NULL;
}

void MyEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < shapeCount; i++)
        if (i != selected)
            pshape[i]->Show(hdc, false);

    if (selected >= 0 && selected < shapeCount)
    {
        HPEN hPen = CreatePen(PS_SOLID, 3, RGB(0, 0, 255));
        HGDIOBJ hPenOld = SelectObject(hdc, hPen);
        pshape[selected]->Show(hdc, false);
        SelectObject(hdc, hPenOld);
        DeleteObject(hPen);
    }
    EndPaint(hWnd, &ps);
}
