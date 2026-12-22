#pragma once
#include "framework.h"

class ObjectProgram
{
private:
    const wchar_t* className;
    const wchar_t* exeName;
    bool Launch() const;
public:
    ObjectProgram(const wchar_t* windowClass, const wchar_t* exe);
    HWND Find() const;
    HWND Open() const;
    void Close() const;
};
