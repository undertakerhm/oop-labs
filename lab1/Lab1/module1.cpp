#include "module1.h"
#include "module1_res.h"

static INT_PTR CALLBACK Step1Proc(HWND hDlg, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_MOD1_NEXT:
            EndDialog(hDlg, 1);
            return (INT_PTR)TRUE;
        case IDCANCEL:
            EndDialog(hDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return (INT_PTR)TRUE;
    }
    return (INT_PTR)FALSE;
}

int Func_MOD1(HWND hWnd)
{
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    INT_PTR res = DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD1_STEP1),
        hWnd, Step1Proc);
    return (res == 1) ? 1 : 0;
}
