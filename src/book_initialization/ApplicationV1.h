#pragma once

#include <string>
#include <format>

#include <directx/d3d12.h>
#include <windows.h>
#include <wrl.h>

namespace Aedon
{
// Book version:

// [x] Create the ID3D12Device using the D3D12CreateDevice function.
// [x] Create an ID3D12Fence object.
// [x] Create the command queue, command list allocator, and main command list.
// [x] Describe and create the swap chain.
// [] Create the descriptor heaps the application requires.
// [] Resize the back buffer and create a render target view to the back buffer.
// [] Create the depth/stencil buffer and its associated depth/stencil view.
// [] Set the viewport and scissor rectangles. 

struct WindowData
{
    std::uint32_t width = 1280;
    std::uint32_t height = 720;
    HWND handle = nullptr;
    RECT windowRect {}; // toggle fs.
};

struct SwapChainAppDesc
{
    std::uint32_t bufferCount = 1;
    DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;
};

class ApplicationV1
{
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
public:
    ~ApplicationV1()
    {
    }

    ApplicationV1()
    {
        HRESULT r = E_FAIL; // an unspecified failure occurred during graphics initialization or rendering (E_FAIL)
        UINT factoryFlags = 0;
        #if defined(_DEBUG) || defined(DEBUG)
            factoryFlags = DXGI_CREATE_FACTORY_DEBUG;
            ComPtr<ID3D12Debug> debugInterface;
            r = D3D12GetDebugInterface(IID_PPV_ARGS(&debugInterface));
            if(FAILED(r))
                throw std::exception("Failed to create ID3D12Debug interface!");

            debugInterface->EnableDebugLayer();
        #endif

        ComPtr<IDXGIFactory6> dxgiFactory; // gpu choice + enumadpaters1 that skips software renderers, for swap chain.
        r = CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(&dxgiFactory));
        if(FAILED(r))
            throw std::exception("Failed to create IDXGIFactory interface!");
        
        ComPtr<IDXGIAdapter1> adapter;
        std::vector<ComPtr<IDXGIAdapter1>> adapterList;
        UINT loop_counter {0u};
        while(dxgiFactory->
            EnumAdapterByGpuPreference(loop_counter++, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter)) != DXGI_ERROR_NOT_FOUND)
        {
            DXGI_ADAPTER_DESC1 desc {};
            adapter->GetDesc1(&desc);

            if(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
            {
                adapter.Reset();
                continue;
            }

            if(SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_2, __uuidof(ID3D12Device), nullptr))) // just check if adapter supports 12_2.
            {
                adapterList.emplace_back(std::move(adapter)); // store it if it supports 12_2
                OutputDebugStringW(std::format(L"Adapter, supports 12_2: {}\n", desc.Description).c_str());
            }
        }

        if(adapterList.empty())
            throw std::exception("No adapter connected to the machine supports 12_2!");

        r = D3D12CreateDevice(adapterList[0].Get(), D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&mStandardDevice)); // 12_2 for mesh shaders and Ray-Tracing. Preferred GPU.
        if(FAILED(r))
            throw std::exception("Failed to create ID3D12Device interface!");

        if(FAILED(mStandardDevice->QueryInterface(__uuidof(ID3D12Device5), reinterpret_cast<void**>(mDevice5.GetAddressOf()))))
            OutputDebugStringW(L"First in line adapter does not support dev5 interface!\n");
        
        r = mStandardDevice->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&mFence));
        if(FAILED(r))
            throw std::exception("Failed to create ID3D12Fence interface!");

        CreateCommandObjects();
        CreateSwapChain(dxgiFactory.Get());
    }

    void CreateCommandObjects()
    {
        // Queue, Alloc, list.
        D3D12_COMMAND_QUEUE_DESC qdesc {};
        qdesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
        qdesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
        if(FAILED(mStandardDevice->CreateCommandQueue(&qdesc, IID_PPV_ARGS(&mCommandQueue))))
            throw std::exception("Failed to create ID3D12CommandQueue interface!");
    
        if(FAILED(mStandardDevice->CreateCommandAllocator(qdesc.Type, IID_PPV_ARGS(&mDirectListAlloc))))
            throw std::exception("Failed to create ID3D12CommandAllocator interface!");
        
        if(FAILED(mStandardDevice->CreateCommandList(0, qdesc.Type, mDirectListAlloc.Get(), nullptr, IID_PPV_ARGS(&mCommandList6))))
            throw std::exception("Failed to create ID3D12GraphicsCommandList6 interface!");

        // Set the cmd list to closed state, as the first time we refer to it, we will reset it. And it needs to ve closed.
        mCommandList6->Close();
    }

    void CreateSwapChain(IDXGIFactory6* pFactory)
    {
        DXGI_SWAP_CHAIN_DESC1 sdesc1 {};
        sdesc1.Width = mWindowData.width;
        sdesc1.Height = mWindowData.height;
        
        sdesc1.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sdesc1.Format = mSwapChainAppDesc.format;
        sdesc1.BufferCount = mSwapChainAppDesc.bufferCount;
        
        sdesc1.SampleDesc.Count = 1;
        sdesc1.SampleDesc.Quality = 0;
        
        sdesc1.Scaling = DXGI_SCALING_NONE;
        sdesc1.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        sdesc1.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
        sdesc1.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

        if(pFactory)
        {
            ComPtr<IDXGISwapChain1> querySwapChain1;
            if(FAILED(pFactory->CreateSwapChainForHwnd(mCommandQueue.Get(), mWindowData.handle, &sdesc1, nullptr, nullptr, querySwapChain1.GetAddressOf())))
                throw std::exception("Failed to create IDXGISwapChain1 interface for HWND!");
            
            querySwapChain1->QueryInterface(__uuidof(IDXGISwapChain4), reinterpret_cast<void**>(mSwapChain4.ReleaseAndGetAddressOf()));
        }
    }
};

}