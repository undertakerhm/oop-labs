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

void ShapeObjectsEditor::ChangeEditor(ShapeEditor* next)
{
    delete pse;
    pse = next;
}

void ShapeObjectsEditor::StartPointEditor()
{
    ChangeEditor(new PointEditor);
}

void ShapeObjectsEditor::StartLineEditor()
{
    ChangeEditor(new LineEditor);
}

void ShapeObjectsEditor::StartRectEditor()
{
    ChangeEditor(new RectEditor);
}

void ShapeObjectsEditor::StartEllipseEditor()
{
    ChangeEditor(new EllipseEditor);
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
    {
        pse->OnPaint(hWnd);
        return;
    }
    PAINTSTRUCT ps;
    BeginPaint(hWnd, &ps);
    EndPaint(hWnd, &ps);
}

void ShapeObjectsEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam)
{
    if (pse)
        pse->OnInitMenuPopup(hWnd, wParam);
}
