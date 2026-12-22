#include "EditHistory.h"

void EditHistory::Clear()
{
    changes.clear();
    savedDepth = 0;
}

void EditHistory::Push(const CellChange& change)
{
    if (Depth() < savedDepth)
        savedDepth = -1;
    changes.push_back(change);
}

CellChange EditHistory::Pop()
{
    CellChange change = changes.back();
    changes.pop_back();
    return change;
}

bool EditHistory::IsEmpty() const
{
    return changes.empty();
}

void EditHistory::MarkSaved()
{
    savedDepth = Depth();
}

bool EditHistory::IsSaved() const
{
    return Depth() == savedDepth;
}

int EditHistory::Depth() const
{
    return static_cast<int>(changes.size());
}
