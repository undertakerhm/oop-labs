#pragma once
#include "framework.h"

class Toolbar
{
private:
    HWND hwndToolBar;
public:
    Toolbar();
    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnSelect(int idCommand);
};
