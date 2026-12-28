#pragma once
/*
Your program doesn't own that object directly. 
It gets an HWND ("handle to a window"), which is just an ID number you use to say "this window" whenever you talk to Windows about it. 
The swap chain needs that HWND so it knows which window to present into.

Whenever something happens to your window (the user resizes it, clicks it, presses a key, clicks the X), 
Windows doesn't call into your code at random. It puts a message into a queue that belongs to your program. 
A message is a small struct: "window X, event WM_SIZE, new size 1280×720".
    The message loop: a loop that keeps taking messages out of the queue.
    The window procedure: a function you write. For each message, 
        Windows calls it and asks "this happened, what do you want to do?" 
        You handle the messages you care about (resize, close) and pass the rest to a default function, 
        DefWindowProc, which does standard behavior like moving or minimizing.

If you used GLFW or SDL with OpenGL: glfwPollEvents() is that message loop, 
and your GLFW callbacks are what the window procedure turns into.
GLFW did all of this for you internally.

In D3D12 tutorials, people usually write it by hand.

Why register first, then create?

There are two steps because Windows separates the template from the actual window:

Registering a window class = creating a template, saved under a name. It holds the settings that are the same for every window made from it, 
    most importantly which window procedure handles its messages, plus cursor and icon.

Creating a window = making one actual window from that template, with the settings specific to it: title, size, position, style.
*/

#include <Windows.h>

namespace Aedon
{

class Win32Init
{
public:
    Win32Init() = default;
    ~Win32Init() = default;
    
    LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    void RegisterWindowClass(HINSTANCE, HINSTANCE, PWSTR, int);
};

}