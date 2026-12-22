#include "module3.h"
#include "module3_res.h"

static const wchar_t* groups[] =
{
    L"ІМ-51", L"ІМ-52", L"ІМ-53", L"ІМ-54", L"ІМ-55",
    L"ІО-51", L"ІО-52", L"ІО-53", L"ІО-54",
    L"ІП-51", L"ІП-52", L"ІП-53", L"ІП-54"
};

static wchar_t chosen[32];

static void FillGroups(HWND hDlg)
{
    for (int i = 0; i < (int)ARRAYSIZE(groups); i++)
        SendDlgItemMessage(hDlg, IDC_MOD3_LIST, LB_ADDSTRING, 0, (LPARAM)groups[i]);
}

static BOOL TakeSelected(HWND hDlg)
{
    LRESULT indx = SendDlgItemMessage(hDlg, IDC_MOD3_LIST, LB_GETCURSEL, 0, 0);
    if (indx == LB_ERR)
        return FALSE;

    LRESULT len = SendDlgItemMessage(hDlg, IDC_MOD3_LIST, LB_GETTEXTLEN,
        (WPARAM)indx, 0);
    if (len == LB_ERR || len >= (LRESULT)ARRAYSIZE(chosen))
        return FALSE;

    SendDlgItemMessage(hDlg, IDC_MOD3_LIST, LB_GETTEXT, (WPARAM)indx, (LPARAM)chosen);
    return TRUE;
}

static INT_PTR CALLBACK GroupsProc(HWND hDlg, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        FillGroups(hDlg);
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_MOD3_LIST:
            if (HIWORD(wParam) == LBN_DBLCLK && TakeSelected(hDlg))
                EndDialog(hDlg, 1);
            return (INT_PTR)TRUE;
        case IDOK:
            if (TakeSelected(hDlg))
                EndDialog(hDlg, 1);
            else
                MessageBox(hDlg, L"Спочатку оберіть групу у списку.", L"Робота2",
                    MB_OK | MB_ICONINFORMATION);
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

int Func_MOD3(HWND hWnd, wchar_t* dest, int destSize)
{
    chosen[0] = L'\0';
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    INT_PTR res = DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD3_GROUPS),
        hWnd, GroupsProc);
    if (res != 1)
        return 0;

    lstrcpyn(dest, chosen, destSize);
    return 1;
}
