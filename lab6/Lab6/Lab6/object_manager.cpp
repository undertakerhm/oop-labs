#include "object_manager.h"

static const UINT_PTR TIMER_ID = 1;
static const UINT ANSWER_TIMEOUT = 15000;
static const int MANAGER_HEIGHT = 140;

ObjectManager::ObjectManager()
    : object2(OBJECT2_CLASS, L"Object2.exe"), object3(OBJECT3_CLASS, L"Object3.exe"),
    hWndObject3(NULL), state(IDLE), status(L"Оберіть у меню Робота - Виконати.")
{
}

bool ObjectManager::IsBusy() const
{
    return state != IDLE;
}

const wchar_t* ObjectManager::Status() const
{
    return status;
}

void ObjectManager::SetState(HWND hWnd, State newState, const wchar_t* newStatus)
{
    state = newState;
    status = newStatus;
    if (state == IDLE)
        KillTimer(hWnd, TIMER_ID);
    else
        SetTimer(hWnd, TIMER_ID, ANSWER_TIMEOUT, NULL);
    InvalidateRect(hWnd, NULL, TRUE);
}

LRESULT ObjectManager::SendCopyData(HWND hWndDest, HWND hWndSrc, void* data, DWORD size)
{
    COPYDATASTRUCT cds = {};
    cds.dwData = COPY_PARAMS;
    cds.cbData = size;
    cds.lpData = data;
    return SendMessage(hWndDest, WM_COPYDATA, (WPARAM)hWndSrc, (LPARAM)&cds);
}

void ObjectManager::ArrangeWindows(HWND hWnd, HWND hWnd2, HWND hWnd3)
{
    RECT area;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &area, 0);
    const int half = (area.right - area.left) / 2;
    const int top = area.top + MANAGER_HEIGHT;
    const int height = area.bottom - top;
    const UINT flags = SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;

    ShowWindowAsync(hWnd, SW_SHOWNOACTIVATE);
    ShowWindowAsync(hWnd2, SW_SHOWNOACTIVATE);
    ShowWindowAsync(hWnd3, SW_SHOWNOACTIVATE);
    SetWindowPos(hWnd2, HWND_TOP, area.left, top, half, height, flags);
    SetWindowPos(hWnd3, HWND_TOP, area.left + half, top, half, height, flags);
    SetWindowPos(hWnd, HWND_TOP, area.left, area.top, 2 * half, MANAGER_HEIGHT, 0);
}

void ObjectManager::Start(HWND hWnd, VectorParams params)
{
    HWND hWndObject2 = object2.Open();
    hWndObject3 = object3.Open();
    if (!hWndObject2 || !hWndObject3)
    {
        SetState(hWnd, IDLE, L"Помилка: не вдалося запустити Object2 або Object3.");
        return;
    }

    ArrangeWindows(hWnd, hWndObject2, hWndObject3);
    SetState(hWnd, WAIT_VECTOR, L"Object2 створює вектор...");
    if (!SendCopyData(hWndObject2, hWnd, &params, sizeof(params)))
        SetState(hWnd, IDLE, L"Помилка: Object2 не прийняв параметри.");
}

void ObjectManager::OnVectorReady(HWND hWnd, bool ok)
{
    if (state != WAIT_VECTOR)
        return;

    if (!ok)
        SetState(hWnd, IDLE, L"Помилка: Object2 не зміг записати дані в Clipboard.");
    else if (!PostMessage(hWndObject3, WM_LAB6_SORT, (WPARAM)hWnd, 0))
        SetState(hWnd, IDLE, L"Помилка: вікно Object3 недоступне.");
    else
        SetState(hWnd, WAIT_SORT, L"Object3 сортує вектор...");
}

void ObjectManager::OnSortReady(HWND hWnd, bool ok)
{
    if (state != WAIT_SORT)
        return;

    SetState(hWnd, IDLE, ok ? L"Готово. Можна виконати ще раз з іншими параметрами."
        : L"Помилка: Object3 не зміг прочитати вектор з Clipboard.");
}

void ObjectManager::OnTimer(HWND hWnd)
{
    if (IsBusy())
        SetState(hWnd, IDLE, L"Помилка: Object2 або Object3 не відповідає.");
}

void ObjectManager::CloseObjects()
{
    object2.Close();
    object3.Close();
}