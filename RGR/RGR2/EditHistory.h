#pragma once

#include <string>
#include <vector>

struct CellChange
{
    int row;
    int column;
    std::wstring oldText;
};

class EditHistory
{
public:
    void Clear();
    void Push(const CellChange& change);
    CellChange Pop();
    bool IsEmpty() const;

    void MarkSaved();
    bool IsSaved() const;

private:
    std::vector<CellChange> changes;
    int savedDepth = 0;

    int Depth() const;
};
