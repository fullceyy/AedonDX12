#include "Win32Init.h"

LRESULT Aedon::Win32Init::WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
    switch(msg)
    {
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, w, l); // default behaviour for the rest.
}

void Aedon::Win32Init::RegisterWindowClass(HINSTANCE, HINSTANCE, PWSTR, int)
{
    
}