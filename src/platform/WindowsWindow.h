#pragma once

#include <cstdint>
#include <string>

#include <directx/d3d12.h>
#include <windows.h>
#include <wrl.h>

namespace Platform
{

struct WindowData
{
    std::uint32_t width = 1280;
    std::uint32_t height = 720;
    const std::string title = "Aedondx12";
};

class WindowsWindow
{
private:
    WindowData mData;
    static constexpr std::uint8_t mNumFrames = 3;
    // bool mUseWarp = false;
    bool mInitialized = false;
    bool mVSync = true;
    bool mFullscreen = false;

    HWND mHandle = nullptr; // window handle;

    // It is needed to store the prev. window dimensions b4 going to fs;
    RECT mWindowRect {}; // for fs state toggle; 

    // DirectX 12
    template <typename T>
    using ComPtr = Microsoft::WRL::ComPtr<T>;
    
    ComPtr<IDXGISwapChain4> mSwapChain; // defines the swap chain, presents rendered image to window;
    
    // backbuffers of swap chain are actually textures (I suppose like a render target);
    // all buffer and texture resources are referenced using ID3D12Resource interface;
    ComPtr<ID3D12Resource> mBackBuffers[mNumFrames]; // [mNumFrames];

    // Render Target Views for the swap chain backbuffers;
    ComPtr<ID3D12DescriptorHeap> mRTVDescriptorHeap;

    UINT mRTVDescriptorSize; // Each RTV's descriptor size is vendor specific; Have to store prevalent size;
    UINT mCurrentBackBufferIdx;
public:
    ~WindowsWindow();

    WindowsWindow() = default;
    
    // WindowsWindow(std::uint32_t pWidth, std::uint32_t pHeight);
    WindowsWindow(const WindowData&& pWindowData);

    constexpr static std::uint8_t GetFrameCount() { return mNumFrames; }
};

}