#include "framework.h"
#include "WindowsProject2.h"

#include <windows.h>
#include <cmath>
#include <string>

// Ідентифікатори команд меню
#define ID_IMAGE_RESET 501
#define ID_SCALE_DOWN 502
#define ID_NIGHT_MODE 503
#define ID_ABOUT 504
#define ID_EXIT 505

// Поточний масштаб зображення
static double gScale = 1.0;


// ============================================================
// Допоміжна функція для малювання підписів
// ============================================================
void DrawTextLabel(HDC dc, int x, int y, const wchar_t* text)
{
    SetBkMode(dc, TRANSPARENT);
    TextOutW(dc, x, y, text, lstrlenW(text));
}

// ============================================================
// Клас "Дорога"
// ============================================================
class Road
{
public:
    void show(HDC dc, int width, int height, bool night)
    {
        HBRUSH roadBrush = CreateSolidBrush(night ? RGB(45, 45, 50)
            : RGB(80, 80, 80));
        HGDIOBJ oldBrush = SelectObject(dc, roadBrush);

        Rectangle(dc, 0, height - 190, width, height);

        SelectObject(dc, oldBrush);
        DeleteObject(roadBrush);

        // Розмітка дороги
        HPEN linePen = CreatePen(PS_SOLID, 5, RGB(255, 255, 180));
        HGDIOBJ oldPen = SelectObject(dc, linePen);

        for (int x = 20; x < width; x += 110)
        {
            MoveToEx(dc, x, height - 95, nullptr);
            LineTo(dc, x + 60, height - 95);
        }

        SelectObject(dc, oldPen);
        DeleteObject(linePen);

        // Узбіччя
        HPEN edgePen = CreatePen(PS_SOLID, 3, RGB(230, 230, 230));
        oldPen = SelectObject(dc, edgePen);

        MoveToEx(dc, 0, height - 185, nullptr);
        LineTo(dc, width, height - 185);

        SelectObject(dc, oldPen);
        DeleteObject(edgePen);
    }
};

// ============================================================
// Клас "Будинок"
// ============================================================
class House
{
public:
    void show(HDC dc, int X, int Y, int scale = 1)
    {
        int w = 150 * scale;
        int h = 120 * scale;

        // Стіни
        HBRUSH wallBrush = CreateSolidBrush(RGB(238, 190, 130));
        HGDIOBJ oldBrush = SelectObject(dc, wallBrush);

        Rectangle(dc, X, Y + 70 * scale,
            X + w, Y + 70 * scale + h);

        SelectObject(dc, oldBrush);
        DeleteObject(wallBrush);

        // Дах
        POINT roof[3] =
        {
            { X - 15 * scale, Y + 70 * scale },
            { X + w + 15 * scale, Y + 70 * scale },
            { X + w / 2, Y }
        };

        HBRUSH roofBrush = CreateSolidBrush(RGB(145, 55, 45));
        oldBrush = SelectObject(dc, roofBrush);
        Polygon(dc, roof, 3);
        SelectObject(dc, oldBrush);
        DeleteObject(roofBrush);

        // Двері
        HBRUSH doorBrush = CreateSolidBrush(RGB(100, 65, 40));
        oldBrush = SelectObject(dc, doorBrush);

        Rectangle(dc,
            X + 58 * scale, Y + 125 * scale,
            X + 92 * scale, Y + 190 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(doorBrush);

        // Вікна
        HBRUSH windowBrush = CreateSolidBrush(RGB(130, 210, 240));
        oldBrush = SelectObject(dc, windowBrush);

        Rectangle(dc,
            X + 18 * scale, Y + 100 * scale,
            X + 52 * scale, Y + 135 * scale);

        Rectangle(dc,
            X + 98 * scale, Y + 100 * scale,
            X + 132 * scale, Y + 135 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(windowBrush);

        // Перемички на вікнах
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(70, 70, 70));
        HGDIOBJ oldPen = SelectObject(dc, pen);

        MoveToEx(dc, X + 35 * scale, Y + 100 * scale, nullptr);
        LineTo(dc, X + 35 * scale, Y + 135 * scale);
        MoveToEx(dc, X + 18 * scale, Y + 117 * scale, nullptr);
        LineTo(dc, X + 52 * scale, Y + 117 * scale);

        MoveToEx(dc, X + 115 * scale, Y + 100 * scale, nullptr);
        LineTo(dc, X + 115 * scale, Y + 135 * scale);
        MoveToEx(dc, X + 98 * scale, Y + 117 * scale, nullptr);
        LineTo(dc, X + 132 * scale, Y + 117 * scale);

        SelectObject(dc, oldPen);
        DeleteObject(pen);
    }
};

// ============================================================
// Клас "Дерево"
// ============================================================
class Tree
{
public:
    void show(HDC dc, int X, int Y, int scale = 1)
    {
        // Стовбур
        HBRUSH trunkBrush = CreateSolidBrush(RGB(105, 65, 35));
        HGDIOBJ oldBrush = SelectObject(dc, trunkBrush);

        Rectangle(dc,
            X - 14 * scale, Y + 75 * scale,
            X + 14 * scale, Y + 170 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(trunkBrush);

        // Крона
        HBRUSH leafBrush = CreateSolidBrush(RGB(45, 145, 65));
        oldBrush = SelectObject(dc, leafBrush);

        Ellipse(dc,
            X - 65 * scale, Y + 25 * scale,
            X + 15 * scale, Y + 110 * scale);

        Ellipse(dc,
            X - 15 * scale, Y,
            X + 65 * scale, Y + 90 * scale);

        Ellipse(dc,
            X - 45 * scale, Y - 30 * scale,
            X + 45 * scale, Y + 65 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(leafBrush);
    }
};

// ============================================================
// Клас "Автомобіль"
// ============================================================
class Car
{
public:
    void show(HDC dc, int X, int Y, bool night, int scale = 1)
    {
        // Основний кузов
        HBRUSH bodyBrush = CreateSolidBrush(RGB(190, 45, 45));
        HGDIOBJ oldBrush = SelectObject(dc, bodyBrush);

        Rectangle(dc,
            X, Y + 35 * scale,
            X + 180 * scale, Y + 90 * scale);

        // Верхня частина автомобіля
        POINT cabin[4] =
        {
            { X + 35 * scale, Y + 35 * scale },
            { X + 70 * scale, Y },
            { X + 135 * scale, Y },
            { X + 160 * scale, Y + 35 * scale }
        };

        Polygon(dc, cabin, 4);

        SelectObject(dc, oldBrush);
        DeleteObject(bodyBrush);

        // Вікна
        HBRUSH glassBrush = CreateSolidBrush(RGB(100, 190, 220));
        oldBrush = SelectObject(dc, glassBrush);

        POINT leftWindow[4] =
        {
            { X + 45 * scale, Y + 31 * scale },
            { X + 75 * scale, Y + 5 * scale },
            { X + 100 * scale, Y + 5 * scale },
            { X + 100 * scale, Y + 31 * scale }
        };

        POINT rightWindow[4] =
        {
            { X + 105 * scale, Y + 5 * scale },
            { X + 130 * scale, Y + 5 * scale },
            { X + 150 * scale, Y + 31 * scale },
            { X + 105 * scale, Y + 31 * scale }
        };

        Polygon(dc, leftWindow, 4);
        Polygon(dc, rightWindow, 4);

        SelectObject(dc, oldBrush);
        DeleteObject(glassBrush);

        // Колеса
        HBRUSH wheelBrush = CreateSolidBrush(RGB(25, 25, 25));
        oldBrush = SelectObject(dc, wheelBrush);

        Ellipse(dc,
            X + 25 * scale, Y + 70 * scale,
            X + 65 * scale, Y + 110 * scale);

        Ellipse(dc,
            X + 120 * scale, Y + 70 * scale,
            X + 160 * scale, Y + 110 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(wheelBrush);

        // Фари
        HBRUSH lightBrush = CreateSolidBrush(night ? RGB(255, 245, 120)
            : RGB(255, 220, 100));
        oldBrush = SelectObject(dc, lightBrush);

        Ellipse(dc,
            X + 165 * scale, Y + 45 * scale,
            X + 178 * scale, Y + 60 * scale);

        SelectObject(dc, oldBrush);
        DeleteObject(lightBrush);
    }
};

// ============================================================
// Малювання фону
// ============================================================
void DrawBackground(HDC dc, int width, int height, bool night)
{
    // Небо
    HBRUSH skyBrush = CreateSolidBrush(
        night ? RGB(25, 35, 70) : RGB(135, 205, 245));

    HGDIOBJ oldBrush = SelectObject(dc, skyBrush);
    Rectangle(dc, 0, 0, width, height - 185);
    SelectObject(dc, oldBrush);
    DeleteObject(skyBrush);

    // Сонце або місяць
    HBRUSH celestialBrush = CreateSolidBrush(
        night ? RGB(235, 235, 210) : RGB(255, 220, 70));

    oldBrush = SelectObject(dc, celestialBrush);
    Ellipse(dc, width - 150, 45, width - 70, 125);
    SelectObject(dc, oldBrush);
    DeleteObject(celestialBrush);

    // Земля
    HBRUSH grassBrush = CreateSolidBrush(
        night ? RGB(35, 80, 45) : RGB(80, 170, 75));

    oldBrush = SelectObject(dc, grassBrush);
    Rectangle(dc, 0, height - 210, width, height - 185);
    SelectObject(dc, oldBrush);
    DeleteObject(grassBrush);
}

// ============================================================
// Загальна композиція
// ============================================================
void DrawScene(HDC dc, int width, int height, bool night)
{
    DrawBackground(dc, width, height, night);

    Road road;
    road.show(dc, width, height, night);

    House house1;
    House house2;
    house1.show(dc, 80, height - 420, 1);
    house2.show(dc, width - 250, height - 390, 1);

    Tree tree1;
    Tree tree2;
    Tree tree3;
    tree1.show(dc, 300, height - 360, 1);
    tree2.show(dc, 470, height - 335, 1);
    tree3.show(dc, width - 370, height - 350, 1);

    Car car1;
    Car car2;
    car1.show(dc, 230, height - 145, night, 1);
    car2.show(dc, width - 430, height - 125, night, 1);

    SetTextColor(dc, night ? RGB(240, 240, 240) : RGB(30, 30, 30));
    DrawTextLabel(dc, 20, 15,
        night ? L"Варіант 5. нічний режим (N)"
        : L"Варіант 5. автомобіль, будинок, дерева, дорога");

    DrawTextLabel(dc, 20, 40,
        L"Меню: Трансформації; N — день/ніч; ЛКМ — інформація; ESC — вихід");
}

// ============================================================
// Створення меню програми
// ============================================================
HMENU CreateProgramMenu()
{
    HMENU mainMenu = CreateMenu();

    HMENU imageMenu = CreatePopupMenu();
    AppendMenuW(imageMenu, MF_STRING, ID_IMAGE_RESET,
        L"Відновити початковий вигляд");

    HMENU transformMenu = CreatePopupMenu();
    AppendMenuW(transformMenu, MF_STRING, ID_SCALE_DOWN,
        L"Зменшити зображення");
    AppendMenuW(transformMenu, MF_STRING, ID_NIGHT_MODE,
        L"День / ніч");

    HMENU helpMenu = CreatePopupMenu();
    AppendMenuW(helpMenu, MF_STRING, ID_ABOUT, L"Про програму");
    AppendMenuW(helpMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(helpMenu, MF_STRING, ID_EXIT, L"Вихід");

    AppendMenuW(mainMenu, MF_POPUP, (UINT_PTR)imageMenu, L"Зображення");
    AppendMenuW(mainMenu, MF_POPUP, (UINT_PTR)transformMenu, L"Трансформації");
    AppendMenuW(mainMenu, MF_POPUP, (UINT_PTR)helpMenu, L"Довідка");

    return mainMenu;
}

// ============================================================
// Віконна процедура
// ============================================================
LRESULT CALLBACK WndProc(HWND hwnd, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    static bool night = false;

    switch (message)
    {
        // --------------------------------------------------------
        // Обробка команд меню
        // --------------------------------------------------------
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_IMAGE_RESET:
            // Повернення до початкового вигляду
            gScale = 1.0;
            night = false;
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;

        case ID_SCALE_DOWN:
            // Зменшення всього зображення на 20%
            gScale *= 0.8;

            // Обмеження мінімального масштабу
            if (gScale < 0.25)
                gScale = 0.25;

            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;

        case ID_NIGHT_MODE:
            night = !night;
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;

        case ID_ABOUT:
            MessageBoxW(
                hwnd,
                L"Лабораторна робота №3, варіант 5.\n"
                L"завдання 2\n"
                L"Композиція: 2 автомобілі, 2 будинки, 3 дерева та дорога.\n"
                L"Додаткова дія: зменшення зображення.",
                L"Про програму",
                MB_OK | MB_ICONINFORMATION);
            return 0;

        case ID_EXIT:
            DestroyWindow(hwnd);
            return 0;
        }
        break;

        // --------------------------------------------------------
        // Малювання вікна з урахуванням масштабу
        // --------------------------------------------------------
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);

        RECT rect{};
        GetClientRect(hwnd, &rect);

        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;

        if (width > 0 && height > 0)
        {
            // Зберігаємо поточні налаштування контексту пристрою
            int savedDC = SaveDC(dc);

            // Розміри зображення після масштабування
            int scaledWidth = (int)(width * gScale);
            int scaledHeight = (int)(height * gScale);

            // Налаштування масштабування графічного контексту
            SetMapMode(dc, MM_ANISOTROPIC);
            SetWindowExtEx(dc, width, height, nullptr);
            SetViewportExtEx(dc, scaledWidth, scaledHeight, nullptr);

            // Розміщення зображення по центру вікна
            SetViewportOrgEx(
                dc,
                (width - scaledWidth) / 2,
                (height - scaledHeight) / 2,
                nullptr);

            // Виклик початкової функції малювання композиції
            DrawScene(dc, width, height, night);

            // Відновлення початкових налаштувань контексту
            RestoreDC(dc, savedDC);
        }

        EndPaint(hwnd, &ps);
        return 0;
    }

    // --------------------------------------------------------
    // Натискання клавіші
    // --------------------------------------------------------
    case WM_KEYDOWN:
    {
        if (wParam == 'N' || wParam == 'n')
        {
            night = !night;
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        else if (wParam == VK_ESCAPE)
        {
            DestroyWindow(hwnd);
        }

        return 0;
    }

    // --------------------------------------------------------
    // Натискання лівої кнопки миші
    // --------------------------------------------------------
    case WM_LBUTTONDOWN:
    {
        MessageBoxW(
            hwnd,
            L"Композиція варіанта 5:\n"
            L"2 автомобілі, 2 будинки, 3 дерева та дорога.",
            L"Інформація",
            MB_OK | MB_ICONINFORMATION);

        return 0;
    }

    // --------------------------------------------------------
    // Зміна розміру вікна
    // --------------------------------------------------------
    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

        // --------------------------------------------------------
        // Закриття вікна
        // --------------------------------------------------------
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// ============================================================
// Головна функція Windows-програми
// ============================================================
int WINAPI WinMain(HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"Variant5Composition";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassW(&wc))
        return 0;

    // Створення меню програми
    HMENU hMenu = CreateProgramMenu();

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Лабораторна робота №3 — Завдання 2 — Варіант 5",
        WS_OVERLAPPEDWINDOW,
        100, 100,
        1000, 700,
        nullptr,
        hMenu,
        hInstance,
        nullptr);

    if (hwnd == nullptr)
        return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG message = {};

    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return (int)message.wParam;
}
