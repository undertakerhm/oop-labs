#include "framework.h"
#include "vector_text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

std::string VectorToText(const std::vector<double>& items)
{
    std::string text;
    char line[40];
    for (double item : items)
    {
        snprintf(line, sizeof(line), "%.17g\r\n", item);
        text += line;
    }
    return text;
}

bool TextToVector(const std::string& text, std::vector<double>& items)
{
    items.clear();
    const char* pos = text.c_str();
    for (;;)
    {
        pos += strspn(pos, " \t\r\n");
        if (*pos == '\0')
            return !items.empty();

        char* end;
        double item = strtod(pos, &end);
        if (end == pos)
            return false;
        items.push_back(item);
        pos = end;
    }
}
