#include "shape_editor.h"
#include "editor.h"

ShapeObjectsEditor::ShapeObjectsEditor(void) : pse(NULL)
{
}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete pse;
    ShapeEditor::DeleteAllShapes();
}

void ShapeObjectsEditor::ChangeEditor(HWND hWnd, ShapeEditor* next)
{
    delete pse;
    pse = next;
    SetWindowText(hWnd, pse->Title());
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd)
{
    ChangeEditor(hWnd, new PointEditor);
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd)
{
    ChangeEditor(hWnd, new LineEditor);
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd)
{
    ChangeEditor(hWnd, new RectEditor);
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd)
{
    ChangeEditor(hWnd, new EllipseEditor);
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd)
{
    if (pse)
        pse->OnLBdown(hWnd);
}

void ShapeObjectsEditor::OnLBup(HWND hWnd)
{
    if (pse)
        pse->OnLBup(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd)
{
    if (pse)
        pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd)
{
    if (pse)
        pse->OnPaint(hWnd);
    else
        ValidateRect(hWnd, NULL);
}
