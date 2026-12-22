#include "MyTable.h"

#include <windowsx.h>
#include <commdlg.h>

#pragma comment(lib, "comdlg32.lib")

class TableApp
{
public:
    int Run(HINSTANCE instance, int showCommand);

private:
    enum Command
    {
        CommandOpen = 101,
        CommandSave,
        CommandSaveAs,
        CommandExit,
        CommandUndo,
        CommandAbout
    };

    HWND window = nullptr;
    MyTableClass table;
    std::wstring fileName;

    HMENU CreateMainMenu() const;
    HACCEL CreateShortcuts() const;
    OPENFILENAMEW FileDialog(wchar_t* buffer, DWORD size, DWORD flags) const;

    void Open();
    bool Save();
    bool SaveAs();
    bool SaveTo(const std::wstring& name);
    bool ConfirmLoss();
    void ShowError(const wchar_t* text) const;
    void UpdateTitle();
    void UpdateMenu();

    void OnCommand(int command);
    LRESULT OnMessage(UINT message, WPARAM wParam, LPARAM lParam);

    static LRESULT CALLBACK WindowProc(HWND window, UINT message,
                                       WPARAM wParam, LPARAM lParam);
};

int TableApp::Run(HINSTANCE instance, int showCommand)
{
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = L"TableAppWindow";
    if (!RegisterClassExW(&windowClass))
        return 1;

    window = CreateWindowExW(0, windowClass.lpszClassName, L"Таблиця",
                             WS_OVERLAPPEDWINDOW | WS_HSCROLL | WS_VSCROLL |
                             WS_CLIPCHILDREN,
                             CW_USEDEFAULT, CW_USEDEFAULT, 1000, 560,
                             nullptr, CreateMainMenu(), instance, this);
    if (!window)
        return 1;

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    HACCEL shortcuts = CreateShortcuts();
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        if (!TranslateAcceleratorW(window, shortcuts, &message))
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    DestroyAcceleratorTable(shortcuts);
    return static_cast<int>(message.wParam);
}

HMENU TableApp::CreateMainMenu() const
{
    HMENU fileMenu = CreatePopupMenu();
    AppendMenuW(fileMenu, MF_STRING, CommandOpen, L"Відкрити...\tCtrl+O");
    AppendMenuW(fileMenu, MF_STRING, CommandSave, L"Записати\tCtrl+S");
    AppendMenuW(fileMenu, MF_STRING, CommandSaveAs, L"Записати як...");
    AppendMenuW(fileMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fileMenu, MF_STRING, CommandExit, L"Вихід");

    HMENU editMenu = CreatePopupMenu();
    AppendMenuW(editMenu, MF_STRING, CommandUndo, L"Відміна\tCtrl+Z");

    HMENU helpMenu = CreatePopupMenu();
    AppendMenuW(helpMenu, MF_STRING, CommandAbout, L"Про програму...");

    HMENU menu = CreateMenu();
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fileMenu), L"Файл");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(editMenu), L"Редагування");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(helpMenu), L"Довідка");
    return menu;
}

HACCEL TableApp::CreateShortcuts() const
{
    ACCEL keys[] =
    {
        { FCONTROL | FVIRTKEY, 'O', CommandOpen },
        { FCONTROL | FVIRTKEY, 'S', CommandSave },
        { FCONTROL | FVIRTKEY, 'Z', CommandUndo }
    };
    return CreateAcceleratorTableW(keys, 3);
}

OPENFILENAMEW TableApp::FileDialog(wchar_t* buffer, DWORD size, DWORD flags) const
{
    OPENFILENAMEW dialog = {};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = window;
    dialog.lpstrFilter = L"Текстові файли (*.txt)\0*.txt\0Усі файли (*.*)\0*.*\0";
    dialog.lpstrFile = buffer;
    dialog.nMaxFile = size;
    dialog.lpstrDefExt = L"txt";
    dialog.Flags = flags | OFN_HIDEREADONLY | OFN_PATHMUSTEXIST;
    return dialog;
}

void TableApp::Open()
{
    table.CommitEdit();
    if (!ConfirmLoss())
        return;

    wchar_t buffer[1024] = L"";
    OPENFILENAMEW dialog = FileDialog(buffer, 1024, OFN_FILEMUSTEXIST);
    if (!GetOpenFileNameW(&dialog))
        return;

    if (!table.Load(buffer))
    {
        ShowError(L"Не вдалося прочитати таблицю з файлу.");
        return;
    }
    fileName = buffer;
    UpdateTitle();
}

bool TableApp::Save()
{
    return SaveTo(fileName);
}

bool TableApp::SaveAs()
{
    table.CommitEdit();

    wchar_t buffer[1024] = L"";
    if (fileName.size() < 1024)
        fileName.copy(buffer, fileName.size());

    OPENFILENAMEW dialog = FileDialog(buffer, 1024, OFN_OVERWRITEPROMPT);
    return GetSaveFileNameW(&dialog) && SaveTo(buffer);
}

bool TableApp::SaveTo(const std::wstring& name)
{
    if (!table.Save(name))
    {
        ShowError(L"Не вдалося записати таблицю у файл.");
        return false;
    }
    fileName = name;
    UpdateTitle();
    return true;
}

bool TableApp::ConfirmLoss()
{
    if (!table.IsModified())
        return true;

    int answer = MessageBoxW(window, L"Таблицю змінено. Записати зміни у файл?",
                             L"Таблиця", MB_YESNOCANCEL | MB_ICONQUESTION);
    if (answer == IDYES)
        return Save();
    return answer == IDNO;
}

void TableApp::ShowError(const wchar_t* text) const
{
    MessageBoxW(window, text, L"Помилка", MB_OK | MB_ICONERROR);
}

void TableApp::UpdateTitle()
{
    std::wstring title = L"Таблиця - " + fileName;
    if (table.IsModified())
        title += L" *";
    SetWindowTextW(window, title.c_str());
}

void TableApp::UpdateMenu()
{
    HMENU menu = GetMenu(window);
    UINT saveState = table.IsLoaded() ? MF_ENABLED : MF_GRAYED;
    UINT undoState = table.CanUndo() ? MF_ENABLED : MF_GRAYED;
    EnableMenuItem(menu, CommandSave, MF_BYCOMMAND | saveState);
    EnableMenuItem(menu, CommandSaveAs, MF_BYCOMMAND | saveState);
    EnableMenuItem(menu, CommandUndo, MF_BYCOMMAND | undoState);
}

void TableApp::OnCommand(int command)
{
    switch (command)
    {
    case CommandOpen:
        Open();
        break;
    case CommandSave:
        Save();
        break;
    case CommandSaveAs:
        SaveAs();
        break;
    case CommandExit:
        SendMessageW(window, WM_CLOSE, 0, 0);
        break;
    case CommandUndo:
        table.Undo();
        break;
    case CommandAbout:
        MessageBoxW(window, L"РГР з ООП, варіант 2\nПлескач Арсен, група ІМ-53",
                    L"Про програму", MB_OK | MB_ICONINFORMATION);
        break;
    }
}

LRESULT TableApp::OnMessage(UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        table.Create(window);
        return 0;
    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED)
            table.OnSize();
        return 0;
    case WM_PAINT:
        table.OnPaint();
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_VSCROLL:
        table.OnVScroll(wParam);
        return 0;
    case WM_HSCROLL:
        table.OnHScroll(wParam);
        return 0;
    case WM_MOUSEWHEEL:
        table.OnMouseWheel(wParam);
        return 0;
    case WM_LBUTTONDOWN:
        table.OnLButtonDown(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_SETFOCUS:
        table.OnSetFocus();
        return 0;
    case WM_INITMENUPOPUP:
        UpdateMenu();
        return 0;
    case WM_COMMAND:
        if (lParam == 0)
            OnCommand(LOWORD(wParam));
        return 0;
    case MyTableClass::ChangedMessage:
        UpdateTitle();
        return 0;
    case WM_CLOSE:
        table.CommitEdit();
        if (ConfirmLoss())
            DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

LRESULT CALLBACK TableApp::WindowProc(HWND window, UINT message,
                                      WPARAM wParam, LPARAM lParam)
{
    if (message == WM_NCCREATE)
    {
        CREATESTRUCTW* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        TableApp* app = static_cast<TableApp*>(create->lpCreateParams);
        app->window = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
    }

    TableApp* app = reinterpret_cast<TableApp*>(
        GetWindowLongPtrW(window, GWLP_USERDATA));
    if (app)
        return app->OnMessage(message, wParam, lParam);
    return DefWindowProcW(window, message, wParam, lParam);
}

int WINAPI wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE,
                    _In_ LPWSTR, _In_ int showCommand)
{
    TableApp app;
    return app.Run(instance, showCommand);
}
