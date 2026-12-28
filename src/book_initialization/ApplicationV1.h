#pragma once

#include <directx/d3d12.h>
#include <dxgi1_6.h>
#include <windows.h>
#include <wrl.h>

#include <cstdint>

#include "DescriptorUtil.h"

namespace Aedon
{
// Book version:

// [x] Create the ID3D12Device using the D3D12CreateDevice function.
// [x] Create an ID3D12Fence object.
// [x] Create the command queue, command list allocator, and main command list.
// [x] Describe and create the swap chain.
// [x] Create the descriptor heaps the application requires.
// [x] Resize the back buffer and create a render target view to the back buffer.
// [x] Create the depth/stencil buffer and its associated depth/stencil view.
// [x] Set the viewport and scissor rectangles. 

// [ ] Make the process DPI-aware.
// [ ] Write the window procedure (WndProc) that handles messages.
// [ ] Register a window class (WNDCLASSEXW).
// [ ] Compute the outer window size from the desired client size (AdjustWindowRect).
// [ ] Create the window (CreateWindowExW) and connect it to your class instance.
// [ ] Show the window.
// [ ] Run the message loop (PeekMessage game loop).
// [ ] Handle WM_SIZE (resize) and WM_DESTROY (quit).
// [ ] Set the entry point / subsystem in CMake.


struct WindowData
{
    std::uint32_t width = 1280;
    std::uint32_t height = 720;
    HWND handle = nullptr;
    RECT windowRect {}; // toggle fs.
};

struct SwapChainAppDesc
{
    static constexpr std::uint32_t bufferCount = 2;
    DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;
};

class ApplicationV1
{
    // Application holds a window, passes window data.
private:
    WindowData mWindowData {};
    SwapChainAppDesc mSwapChainAppDesc {};
    
    template <typename T>
    using ComPtr = Microsoft::WRL::ComPtr<T>;

    ComPtr<IDXGIAdapter> mAdapter;
    ComPtr<ID3D12Device> mStandardDevice;
    ComPtr<ID3D12Device5> mDevice5;
    ComPtr<ID3D12Fence> mFence;

    ComPtr<ID3D12CommandQueue> mCommandQueue;
    ComPtr<ID3D12CommandAllocator> mDirectListAlloc;
    ComPtr<ID3D12GraphicsCommandList6> mCommandList6;

    ComPtr<IDXGISwapChain4> mSwapChain4;
    std::uint32_t mCurrentBackBuffer = 0;
    ComPtr<ID3D12Resource> mSwapChainBuffers[SwapChainAppDesc::bufferCount];
    ComPtr<ID3D12Resource> mDepthStencilBuffer;

    DescriptorHeapUtil mRtvDescriptorHeap;
    DescriptorHeapUtil mDsvDescriptorHeap;
public:
    ~ApplicationV1() = default;

    ApplicationV1();

    void CreateCommandObjects();

    void CreateSwapChain(IDXGIFactory6* pFactory); // I may have to accomodate the fact that swapchain object has to be reconstructible at runtime.

    CD3DX12_CPU_DESCRIPTOR_HANDLE GetCurrentBackBufferView() { return mRtvDescriptorHeap.GetCpuHandle(mCurrentBackBuffer); }
    CD3DX12_CPU_DESCRIPTOR_HANDLE GetDepthStencilView() { return mDsvDescriptorHeap.GetCpuHandle(0); }

    void RunApp();
};

}