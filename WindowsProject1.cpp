#include "framework.h"
#include "WindowsProject1.h"

#include <windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

#define ID_EDIT_X 101
#define ID_EDIT_Y 102
#define ID_EDIT_Z 103
#define ID_BUTTON 104
#define ID_RESULT 105

static HWND hX, hY, hZ, hResult;

static void AddLabel(HWND parent, HINSTANCE instance, const wchar_t* text,
    int x, int y, int w, int h) {
    CreateWindowW(L"STATIC", text, WS_CHILD | WS_VISIBLE,
        x, y, w, h, parent, nullptr, instance, nullptr);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HINSTANCE inst = reinterpret_cast<LPCREATESTRUCTW>(lParam)->hInstance;
        AddLabel(hwnd, inst, L"Введіть значення x, y та z:", 25, 20, 300, 25);

        AddLabel(hwnd, inst, L"x =", 30, 65, 30, 25);
        hX = CreateWindowW(L"EDIT", L"2", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            65, 62, 100, 26, hwnd, (HMENU)ID_EDIT_X, inst, nullptr);

        AddLabel(hwnd, inst, L"y =", 190, 65, 30, 25);
        hY = CreateWindowW(L"EDIT", L"3", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            225, 62, 100, 26, hwnd, (HMENU)ID_EDIT_Y, inst, nullptr);

        AddLabel(hwnd, inst, L"z =", 350, 65, 30, 25);
        hZ = CreateWindowW(L"EDIT", L"4", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            385, 62, 100, 26, hwnd, (HMENU)ID_EDIT_Z, inst, nullptr);

        CreateWindowW(L"BUTTON", L"Обчислити", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            30, 115, 130, 32, hwnd, (HMENU)ID_BUTTON, inst, nullptr);

        AddLabel(hwnd, inst, L"Результат:", 30, 170, 100, 25);
        hResult = CreateWindowW(L"STATIC", L"—", WS_CHILD | WS_VISIBLE,
            135, 170, 350, 28, hwnd, (HMENU)ID_RESULT, inst, nullptr);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BUTTON) {
            wchar_t bx[128]{}, by[128]{}, bz[128]{};
            GetWindowTextW(hX, bx, 128);
            GetWindowTextW(hY, by, 128);
            GetWindowTextW(hZ, bz, 128);

            wchar_t* ex = nullptr; wchar_t* ey = nullptr; wchar_t* ez = nullptr;
            double x = wcstod(bx, &ex);
            double y = wcstod(by, &ey);
            double z = wcstod(bz, &ez);

            auto valid = [](const wchar_t* s, wchar_t* end) {
                while (*s == L' ' || *s == L'\t') ++s;

                if (s == end) return false;

                while (*end == L' ' || *end == L'\t') ++end;

                return *end == L'\0';
                };

            if (!valid(bx, ex) || !valid(by, ey) || !valid(bz, ez)) {
                SetWindowTextW(hResult, L"Помилка: введіть коректні числа.");
            }
            else {
                double f = x * x - x * y + z * z;
                std::wostringstream ss;
                ss << std::setprecision(12) << f;
                SetWindowTextW(hResult, ss.str().c_str());
            }
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"Variant5Task1Window";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 0;

    HWND hwnd = CreateWindowW(CLASS_NAME, L"Лабораторна робота №3 — Завдання 1",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 540, 270, nullptr, nullptr, hInst, nullptr);
    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
