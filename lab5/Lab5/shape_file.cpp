#include "shape_file.h"
#include "shape.h"
#include "my_editor.h"
#include <stdio.h>
#include <string.h>
#include <vector>

static const int LINE_SIZE = 256;

static bool WriteShape(FILE* file, const Shape& shape)
{
    char name[LINE_SIZE];
    if (!WideCharToMultiByte(CP_UTF8, 0, shape.Name(), -1, name, LINE_SIZE, NULL, NULL))
        return false;

    long x1, y1, x2, y2;
    shape.Get(x1, y1, x2, y2);
    return fprintf(file, "%s\t%ld\t%ld\t%ld\t%ld\r\n", name, x1, y1, x2, y2) > 0;
}

static Shape* ReadShape(char* line, ShapeFile::ShapeFactory create)
{
    if (strncmp(line, "\xEF\xBB\xBF", 3) == 0)
        line += 3;

    char* tab = strchr(line, '\t');
    if (!tab)
        return NULL;
    *tab = '\0';

    long value[4];
    char* pos = tab + 1;
    for (long& v : value)
    {
        char* end;
        v = strtol(pos, &end, 10);
        if (end == pos)
            return NULL;
        pos = end;
    }

    wchar_t name[LINE_SIZE];
    if (!MultiByteToWideChar(CP_UTF8, 0, line, -1, name, LINE_SIZE))
        return NULL;

    Shape* shape = create(name);
    if (shape)
        shape->Set(value[0], value[1], value[2], value[3]);
    return shape;
}

bool ShapeFile::Append(const wchar_t* path, const Shape& shape)
{
    FILE* file = NULL;
    if (_wfopen_s(&file, path, L"ab") != 0)
        return false;

    bool ok = WriteShape(file, shape);
    return fclose(file) == 0 && ok;
}

bool ShapeFile::Save(const wchar_t* path, const MyEditor& editor)
{
    FILE* file = NULL;
    if (_wfopen_s(&file, path, L"wb") != 0)
        return false;

    bool ok = true;
    for (int i = 0; i < editor.Count(); i++)
        ok = WriteShape(file, *editor.Get(i)) && ok;
    return fclose(file) == 0 && ok;
}

bool ShapeFile::Load(const wchar_t* path, MyEditor& editor, ShapeFactory create)
{
    FILE* file = NULL;
    if (_wfopen_s(&file, path, L"rb") != 0)
        return false;

    std::vector<Shape*> shapes;
    char line[LINE_SIZE];
    while (fgets(line, LINE_SIZE, file))
        if (Shape* shape = ReadShape(line, create))
            shapes.push_back(shape);
    fclose(file);

    if (shapes.empty())
        return false;

    editor.Clear();
    for (Shape* shape : shapes)
        editor.Add(shape);
    return true;
}
