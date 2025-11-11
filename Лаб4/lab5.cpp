///////////////////////////////////////////////////////////
//	Test.cpp
//
#define  STRICT
#define  WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers

#include <Windows.h>
#include "resource.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

#define SCLASS "a;eohgqeruiopugoqeig"

#define WINDOW_HEIGTH 0.5
#define WINDOW_WIDTH 0.5

#define EXAMPLE_TEXT "Test text"
#define ID_TIMER 1
#define TIME_OUT_VALUE 500
#define RESIZE 15

struct Font {
    int fontSize;
    int fontAngle;
};

int WINAPI  WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE, // hPrevInstance,
    _In_ LPSTR, // lpCmdLine,
    _In_ int nCmdShow
)
{

    LPCTSTR szClass = SCLASS;

    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = szClass;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    ::RegisterClass(&wc);

    int screen_width = GetSystemMetrics(SM_CXSCREEN);
    int screen_heigth = GetSystemMetrics(SM_CYSCREEN);

    // Create Main window
    HMENU hMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MENU1));
    HWND hWnd = ::CreateWindow(szClass, "Test", WS_OVERLAPPEDWINDOW,
        (int)((screen_width - (screen_width * WINDOW_WIDTH)) / 2),
        (int)((screen_heigth - (screen_heigth * WINDOW_HEIGTH)) / 2),
        (int)(screen_width * WINDOW_WIDTH),
        (int)(screen_heigth * WINDOW_HEIGTH),
        NULL, hMenu, hInstance, NULL);
    if (hWnd == NULL) {
        return -1;
    }

    ::ShowWindow(hWnd, nCmdShow);

    Font ft; 
    ft.fontSize = 50;
    ft.fontAngle = 0; 
    SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)&ft);

    MSG msg;
    while (::GetMessage(&msg, NULL, 0, 0)) { // idle
        ::DispatchMessage(&msg);
    }

    return 0;
}
//=========================================================

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message) {
    case WM_CREATE: {
        SetTimer(hWnd, ID_TIMER, TIME_OUT_VALUE, NULL);
        return 0;
    }
    case WM_COMMAND: {
        switch (LOWORD(wParam)) {
        case ID_FILE_EXIT: {
            DestroyWindow(hWnd);
            return 0;
        }
        case ID_ACTION_START: {
            SetTimer(hWnd, ID_TIMER, TIME_OUT_VALUE, NULL);
            EnableMenuItem(GetMenu(hWnd), ID_ACTION_START, MF_GRAYED);
            EnableMenuItem(GetMenu(hWnd), ID_ACTION_STOP, MF_ENABLED);
            InvalidateRect(hWnd, NULL, TRUE);
            return 0;
        }
        case ID_ACTION_STOP: {
            KillTimer(hWnd, ID_TIMER);
            EnableMenuItem(GetMenu(hWnd), ID_ACTION_START, MF_ENABLED);
            EnableMenuItem(GetMenu(hWnd), ID_ACTION_STOP, MF_GRAYED);
            InvalidateRect(hWnd, NULL, TRUE);
            return 0;
        }           
        }
        return 0;
    }
    case WM_TIMER: {
        Font* ft = (Font*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        ft->fontAngle += 150;
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
    }
    case WM_SIZE: {
        InvalidateRect(hWnd, NULL, true);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps = { 0 };
        HDC hDc = BeginPaint(hWnd, &ps);
        Font* ft = (Font*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        HFONT font = CreateFont(ft->fontSize, 0, ft->fontAngle, ft->fontAngle, FW_NORMAL,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_CHARACTER_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, TEXT("Calibri"));
        SelectObject(hDc, font);
        SetTextAlign(hDc, TA_CENTER | TA_BASELINE);

        RECT rect = { 0 };
        GetClientRect(hWnd, &rect);
        TextOut(hDc, rect.right / 2, rect.bottom / 2, EXAMPLE_TEXT, (int)lstrlen(EXAMPLE_TEXT));

        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_LBUTTONUP: {
        Font* ft = (Font*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        ft->fontSize += RESIZE;
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
    }
    case WM_RBUTTONUP: {
        Font* ft = (Font*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        if (ft->fontSize > RESIZE)
        {
            ft->fontSize -= RESIZE;
            InvalidateRect(hWnd, NULL, TRUE);
        }
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hWnd, ID_TIMER);
        ::PostQuitMessage(0);
        return 0;
    }

    return ::DefWindowProc(hWnd, message, wParam, lParam);
}
//=========================================================