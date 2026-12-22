#include "params_dialog.h"
#include "params_dialog_res.h"
#include <math.h>
#include <stdlib.h>
#include <wchar.h>

static const double MAX_ABS_VALUE = 1e100;

static bool ReadNumber(HWND hDlg, int id, double& value)
{
    wchar_t text[64];
    if (GetDlgItemText(hDlg, id, text, ARRAYSIZE(text)) == 0)
        return false;

    if (wchar_t* comma = wcschr(text, L','))
        *comma = L'.';

    wchar_t* end;
    value = wcstod(text, &end);
    while (*end == L' ')
        end++;
    return end != text && *end == L'\0' && fabs(value) <= MAX_ABS_VALUE;
}

static const wchar_t* ReadParams(HWND hDlg, VectorParams& params)
{
    double n;
    if (!ReadNumber(hDlg, IDC_EDIT_N, n) || n != floor(n) || n < 1 || n > MAX_VECTOR_SIZE)
        return L"n має бути цілим числом від 1 до 10000.";
    if (!ReadNumber(hDlg, IDC_EDIT_MIN, params.minValue))
        return L"Min має бути числом.";
    if (!ReadNumber(hDlg, IDC_EDIT_MAX, params.maxValue))
        return L"Max має бути числом.";
    if (params.minValue > params.maxValue)
        return L"Min не може бути більшим за Max.";

    params.n = (int)n;
    return NULL;
}

static INT_PTR CALLBACK ParamsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        SetWindowLongPtr(hDlg, GWLP_USERDATA, (LONG_PTR)lParam);
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            VectorParams entered = {};
            if (const wchar_t* error = ReadParams(hDlg, entered))
            {
                MessageBox(hDlg, error, L"Lab6", MB_OK | MB_ICONWARNING);
                return (INT_PTR)TRUE;
            }
            *(VectorParams*)GetWindowLongPtr(hDlg, GWLP_USERDATA) = entered;
            EndDialog(hDlg, 1);
            return (INT_PTR)TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

bool AskParams(HWND hWnd, VectorParams& params)
{
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    return DialogBoxParam(hInst, MAKEINTRESOURCE(IDD_PARAMS), hWnd,
        ParamsProc, (LPARAM)&params) == 1;
}
