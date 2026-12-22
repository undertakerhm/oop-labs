#pragma once
#include "framework.h"

class Shape;
class MyEditor;

class ShapeFile
{
public:
    typedef Shape* (*ShapeFactory)(const wchar_t* name);
    static bool Append(const wchar_t* path, const Shape& shape);
    static bool Save(const wchar_t* path, const MyEditor& editor);
    static bool Load(const wchar_t* path, MyEditor& editor, ShapeFactory create);
};
