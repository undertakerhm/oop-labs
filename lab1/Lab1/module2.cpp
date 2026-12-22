#include "module2.h"
#include "module2_res.h"

static INT_PTR CALLBACK Step2Proc(HWND hDlg, UINT message,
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
        case IDOK:
            EndDialog(hDlg, 1);
            return (INT_PTR)TRUE;
        case IDC_MOD2_BACK:
            EndDialog(hDlg, -1);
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

int Func_MOD2(HWND hWnd)
{
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    INT_PTR res = DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD2_STEP2),
        hWnd, Step2Proc);
    if (res == 1)
        return 1;
    if (res == -1)
        return -1;
    return 0;
}
