#include "TableData.h"

#include <filesystem>
#include <fstream>
#include <iterator>

#include <windows.h>

static const char Utf8Bom[] = "\xEF\xBB\xBF";
static const unsigned int CyrillicCodePage = 1251;

bool TableData::Load(const std::wstring& fileName)
{
    std::ifstream file(std::filesystem::path(fileName), std::ios::binary);
    if (!file)
        return false;

    std::string bytes((std::istreambuf_iterator<char>(file)),
                      std::istreambuf_iterator<char>());
    if (bytes.find('\0') != std::string::npos)
        return false;

    std::wstring text;
    if (!Decode(bytes, text))
        return false;

    Parse(text);
    return true;
}

bool TableData::Save(const std::wstring& fileName)
{
    std::string bytes;
    if (!Encode(Serialize(), bytes))
        return false;

    std::ofstream file(std::filesystem::path(fileName), std::ios::binary);
    if (!file)
        return false;

    file.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    file.close();
    return file.good();
}

int TableData::RowCount() const
{
    return static_cast<int>(rows.size());
}

int TableData::ColumnCount() const
{
    return columnCount;
}

const std::wstring& TableData::GetCell(int row, int column) const
{
    return rows[row][column];
}

void TableData::SetCell(int row, int column, const std::wstring& text)
{
    rows[row][column] = text;
}

bool TableData::Decode(const std::string& bytes, std::wstring& text)
{
    hasBom = bytes.compare(0, 3, Utf8Bom) == 0;
    const char* source = bytes.data() + (hasBom ? 3 : 0);
    int length = static_cast<int>(bytes.size()) - (hasBom ? 3 : 0);

    text.clear();
    codePage = CP_UTF8;
    if (length == 0)
        return true;

    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                   source, length, nullptr, 0);
    if (size == 0)
    {
        codePage = CyrillicCodePage;
        size = MultiByteToWideChar(codePage, 0, source, length, nullptr, 0);
    }
    if (size == 0)
        return false;

    text.resize(size);
    return MultiByteToWideChar(codePage, 0, source, length, &text[0], size) == size;
}

bool TableData::Encode(const std::wstring& text, std::string& bytes)
{
    int length = static_cast<int>(text.size());

    if (codePage == CyrillicCodePage)
    {
        BOOL hasLostCharacters = FALSE;
        WideCharToMultiByte(codePage, WC_NO_BEST_FIT_CHARS, text.data(), length,
                            nullptr, 0, nullptr, &hasLostCharacters);
        if (hasLostCharacters)
            codePage = CP_UTF8;
    }

    int size = WideCharToMultiByte(codePage, 0, text.data(), length,
                                   nullptr, 0, nullptr, nullptr);
    if (size == 0)
        return false;

    std::string encoded(size, '\0');
    WideCharToMultiByte(codePage, 0, text.data(), length,
                        &encoded[0], size, nullptr, nullptr);
    bytes = (hasBom ? Utf8Bom : "") + encoded;
    return true;
}

void TableData::Parse(const std::wstring& text)
{
    rows.assign(1, Row(1));

    for (size_t i = 0; i < text.size(); ++i)
    {
        wchar_t symbol = text[i];
        if (symbol == L'\t')
            rows.back().emplace_back();
        else if (symbol == L'\n')
            rows.emplace_back(1);
        else if (symbol != L'\r')
            rows.back().back() += symbol;
    }

    if (rows.size() > 1 && text.back() == L'\n')
        rows.pop_back();

    size_t widest = 0;
    for (const Row& row : rows)
        if (row.size() > widest)
            widest = row.size();

    for (Row& row : rows)
        row.resize(widest);

    columnCount = static_cast<int>(widest);
}

std::wstring TableData::Serialize() const
{
    std::wstring text;
    for (const Row& row : rows)
    {
        for (size_t column = 0; column < row.size(); ++column)
        {
            if (column > 0)
                text += L'\t';
            text += row[column];
        }
        text += L"\r\n";
    }
    return text;
}
