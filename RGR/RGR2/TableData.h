#pragma once

#include <string>
#include <vector>

class TableData
{
public:
    bool Load(const std::wstring& fileName);
    bool Save(const std::wstring& fileName);

    int RowCount() const;
    int ColumnCount() const;
    const std::wstring& GetCell(int row, int column) const;
    void SetCell(int row, int column, const std::wstring& text);

private:
    using Row = std::vector<std::wstring>;

    std::vector<Row> rows;
    int columnCount = 0;
    unsigned int codePage = 65001;
    bool hasBom = false;

    bool Decode(const std::string& bytes, std::wstring& text);
    bool Encode(const std::wstring& text, std::string& bytes);
    void Parse(const std::wstring& text);
    std::wstring Serialize() const;
};
