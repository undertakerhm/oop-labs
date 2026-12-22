#pragma once
#include "framework.h"
#include <string>

bool PutTextToClipboard(HWND hWnd, const std::string& text);
bool GetTextFromClipboard(HWND hWnd, std::string& text);
