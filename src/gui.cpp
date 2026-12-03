#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

#include <array>
#include <string>

#include "robrun/offsets.hpp"

#pragma comment(lib, "Comctl32.lib")

namespace {
constexpr int kListId = 1001;
HWND g_list = nullptr;

struct Row { const wchar_t* category; const wchar_t* name; const wchar_t* value; const wchar_t* kind; };
constexpr std::array<Row, 33> kRows{{
    {L"Global", L"GameObjectManager", L"0x2230768", L"UnityPlayer + offset"},
    {L"Core", L"GameModel.BattleModel", L"0x10", L"Field"},
    {L"Core", L"BattleModel.AimTargetModel", L"0x198", L"Field"},
    {L"Core", L"BattleModel.BattleEntitiesModel", L"0x90", L"Field"},
    {L"Core", L"UnityEntry.Game", L"0x28", L"Field"},
    {L"Camera", L"AimTargetModel.CharacterId", L"0x10", L"Field"},
    {L"Camera", L"AimTargetModel.TargetType", L"0x14", L"Field"},
    {L"Camera", L"CameraState.FieldOfView", L"0xB0", L"Field"},
    {L"Camera", L"CameraState.RawPosition", L"0xFC", L"Field"},
    {L"Camera", L"PlayerRotationInputModel.Yaw", L"0x10", L"Field"},
    {L"Entities", L"BattleCharacterModel.LookDirection", L"0x70", L"Field"},
    {L"Entities", L"BattleEntitiesModel.Models", L"0x50", L"Field"},
    {L"Entities", L"BattleUpdater.BattleEntitiesUpdater", L"0x90", L"Field"},
    {L"World", L"WorldEntitiesModel.Containers", L"0x20", L"Field"},
    {L"World", L"WorldEntitiesModel.Loots", L"0x38", L"Field"},
    {L"World", L"WorldEntitiesModel.Doors", L"0x48", L"Field"},
    {L"World", L"WorldEntitiesModel.Cars", L"0x60", L"Field"},
    {L"Vehicles", L"CarModel.Transform", L"0xC0", L"Field"},
    {L"Vehicles", L"CarHandling.ForwardMaxVelocity", L"0x10", L"Field"},
    {L"Vehicles", L"HelicopterModel.Transform", L"0x70", L"Field"},
    {L"Voice", L"BattleCharacterSlotData.Nickname", L"0x30", L"Field"},
    {L"RVA / UnityPlayer", L"ProcessActiveCamera push call", L"0xDCFA68", L"RVA"},
    {L"RVA / UnityPlayer", L"PushStateToUnityCamera", L"0xDCFAF0", L"RVA"},
    {L"RVA / UnityPlayer", L"OutputCamera", L"0xDD1780", L"RVA"},
    {L"RVA / UnityPlayer", L"Cursor lock add", L"0xF15C00", L"RVA"},
    {L"RVA / UnityPlayer", L"Cursor lock remove", L"0xF15C70", L"RVA"},
    {L"RVA / GameAssembly", L"SetRotation", L"0xC4A800", L"RVA"},
    {L"RVA / GameAssembly", L"Camera.GetFieldOfView", L"0x61F3340", L"RVA"},
    {L"RVA / GameAssembly", L"Camera.SetClearColour", L"0x61F5DB0", L"RVA"},
    {L"RVA / GameAssembly", L"Fog get", L"0x6223D40", L"RVA"},
    {L"RVA / GameAssembly", L"Fog set", L"0x62246F0", L"RVA"},
    {L"RVA / GameAssembly", L"GameObject.SetActive", L"0x62A0DC0", L"RVA"},
    {L"RVA / GameAssembly", L"Transform.GetPosition", L"0x62E3960", L"RVA"},
    {L"RVA / GameAssembly", L"Renderer.GetColour", L"0x62E3B60", L"RVA"}
}};

void add_column(HWND list, int index, const wchar_t* title, int width) {
    LVCOLUMNW column{};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    column.pszText = const_cast<wchar_t*>(title);
    column.cx = width;
    column.iSubItem = index;
    ListView_InsertColumn(list, index, &column);
}

void add_row(HWND list, int index, const Row& row) {
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = index;
    item.iSubItem = 0;
    item.pszText = const_cast<wchar_t*>(row.category);
    const int inserted = ListView_InsertItem(list, &item);
    ListView_SetItemText(list, inserted, 1, const_cast<wchar_t*>(row.name));
    ListView_SetItemText(list, inserted, 2, const_cast<wchar_t*>(row.value));
    ListView_SetItemText(list, inserted, 3, const_cast<wchar_t*>(row.kind));
}

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES};
        InitCommonControlsEx(&controls);

        const std::wstring buildText =
            L"ROBRUN  |  UnityPlayer.dll size 0x2426000  timestamp 0x6A28669F"
            L"  |  GameAssembly.dll size 0x8FF3000  timestamp 0x6AFC1686";
        CreateWindowW(L"STATIC", buildText.c_str(), WS_CHILD | WS_VISIBLE,
                      16, 14, 940, 24, window, nullptr, nullptr, nullptr);
        CreateWindowW(L"STATIC",
            L"Read-only offset dashboard - values are reference data; no process memory is modified.",
            WS_CHILD | WS_VISIBLE, 16, 40, 940, 22, window, nullptr, nullptr, nullptr);

        g_list = CreateWindowW(WC_LISTVIEWW, L"",
            WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
            16, 72, 940, 540, window, reinterpret_cast<HMENU>(kListId),
            GetModuleHandleW(nullptr), nullptr);
        ListView_SetExtendedListViewStyle(g_list, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
        add_column(g_list, 0, L"Category", 170);
        add_column(g_list, 1, L"Name", 430);
        add_column(g_list, 2, L"Value", 130);
        add_column(g_list, 3, L"Type", 170);
        for (std::size_t i = 0; i < kRows.size(); ++i) add_row(g_list, static_cast<int>(i), kRows[i]);
        return 0;
    }
    case WM_SIZE:
        if (g_list) MoveWindow(g_list, 16, 72, LOWORD(lparam) - 32, HIWORD(lparam) - 88, TRUE);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}
} // namespace

namespace robrun {
int run_gui() {
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    const wchar_t className[] = L"RobrunOffsetDashboard";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return 1;

    HWND window = CreateWindowExW(0, className, L"Robrun - Offset Dashboard",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1000, 680,
        nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
} // namespace robrun
#else
namespace robrun { int run_gui() { return 0; } }
#endif
