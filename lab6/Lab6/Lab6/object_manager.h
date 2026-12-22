#pragma once
#include "protocol.h"
#include "object_program.h"

class ObjectManager
{
private:
    enum State { IDLE, WAIT_VECTOR, WAIT_SORT };
    ObjectProgram object2;
    ObjectProgram object3;
    HWND hWndObject3;
    State state;
    const wchar_t* status;
    void SetState(HWND hWnd, State newState, const wchar_t* newStatus);
    static LRESULT SendCopyData(HWND hWndDest, HWND hWndSrc, void* data, DWORD size);
    static void ArrangeWindows(HWND hWnd, HWND hWnd2, HWND hWnd3);
public:
    ObjectManager();
    bool IsBusy() const;
    const wchar_t* Status() const;
    void Start(HWND hWnd, VectorParams params);
    void OnVectorReady(HWND hWnd, bool ok);
    void OnSortReady(HWND hWnd, bool ok);
    void OnTimer(HWND hWnd);
    void CloseObjects();
};
