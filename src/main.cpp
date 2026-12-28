
/*
[] Register the window class
[] Create the window
[] Query the GPU adapters
[] Create a DirectX 12 device
[] Create a command queue
[] Create a swap chain
[] Create command allocator & command list
[] Handle GPU synchronization
[] Update & Render
[] Handle resizing
[] Handle full-screen toggling

Book version:

[] Create the ID3D12Device using the D3D12CreateDevice function.
[] Create an ID3D12Fence object.
[] Create the command queue, command list allocator, and main command list.
[] Describe and create the swap chain.
[] Create the descriptor heaps the application requires.
[] Resize the back buffer and create a render target view to the back buffer.
[] Create the depth/stencil buffer and its associated depth/stencil view.
[] Set the viewport and scissor rectangles. 

*/

#include "platform/WindowsWindow.h"
using namespace Platform;

#include <cstdint>
#include <wrl.h>
using namespace Microsoft::WRL;

// @GPU Related
// Graphics Device
ComPtr<ID3D12Device> gDevice;

// Passed commands queue
ComPtr<ID3D12CommandQueue> gCmdQueue;

// GPU commands are first recorded in GraphicsCommandList,
// generally a single command list is needed for single-thread;
// This CmdList variable is used to store the ptr to the actual list;
ComPtr<ID3D12GraphicsCommandList> gCmdList;

// Acommodates once, does not let new intakes until accomodated once are released;
// Serves as backing memory for recording the GPU cmd's into CmdList;
// Attempting to reset it before cmd queue has finished executing stored commands,
// results in COMMAND_ALLOCATOR_SYNC error in debug layer;
// Must be at least one allocator for each render frame(mNumFrames is 3),
// hence we get 3 allocators for each render target view;
ComPtr<ID3D12CommandAllocator> gCmdAllocators[WindowsWindow::GetFrameCount()];


// @ Interim - Synchronization objects
// Fence object
ComPtr<ID3D12Fence> gFence;
std::uint64_t gFenceValue = 0;
std::uint64_t gFrameFenceValues[WindowsWindow::GetFrameCount()] = {};

// handle to an OS event object that will be used to receive the notification that -
// - the fence has reached a specific value;
HANDLE gFenceEvent;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

WindowData gWindowInfo;

void ParseCommandLineArgs()
{
    int argc;
    wchar_t** argv = ::CommandLineToArgvW(::GetCommandLineW(), &argc);
    for(auto i = 0u; i < static_cast<unsigned int>(argc); ++i)
    {
        if (::wcscmp(argv[i], L"-w") == 0 || ::wcscmp(argv[i], L"--width") == 0)
        {
            gWindowInfo.width = ::wcstol(argv[++i], nullptr, 10);
        }
        if (::wcscmp(argv[i], L"-h") == 0 || ::wcscmp(argv[i], L"--height") == 0)
        {
            gWindowInfo.height = ::wcstol(argv[++i], nullptr, 10);
        }
        // if (::wcscmp(argv[i], L"-warp") == 0 || ::wcscmp(argv[i], L"--warp") == 0)
        // {
        //     g_UseWarp = true;
        // }
    }
    ::LocalFree(argv);
}

void EnableDebugLayer()
{
    #if defined (_DEBUG)
        ComPtr<ID3D12Debug> debugInterface;
        HRESULT hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debugInterface));
        if(FAILED(hr))
            throw std::exception("Debug Interface not initialized!");
        debugInterface->EnableDebugLayer();
    #endif
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    // D3D12HelloWindow sample(1280, 720, L"D3D12 Hello Window");
    // return Win32Application::Run(&sample, hInstance, nCmdShow);
}