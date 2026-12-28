#include "ApplicationV1.h"
#include <string>
#include <format>
#include <exception>

Aedon::ApplicationV1::ApplicationV1()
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

    mRtvDescriptorHeap.Init(mStandardDevice.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_RTV, mSwapChainAppDesc.bufferCount);
    mDsvDescriptorHeap.Init(mStandardDevice.Get(), D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1);

    for(auto i = 0u; i < SwapChainAppDesc::bufferCount; i++)
    {
        if(FAILED(mSwapChain4->GetBuffer(i, IID_PPV_ARGS(&mSwapChainBuffers[i]))))
            throw std::exception("Failed to get buffer from SwapChain!");

        mStandardDevice->CreateRenderTargetView(mSwapChainBuffers[i].Get(), nullptr, mRtvDescriptorHeap.GetCpuHandle(i));
    }

    D3D12_RESOURCE_DESC dsdesc {};
    dsdesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    dsdesc.Width = mWindowData.width;
    dsdesc.Height = mWindowData.height;
    dsdesc.Alignment = 0;
    dsdesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    dsdesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    dsdesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
    dsdesc.SampleDesc = (DXGI_SAMPLE_DESC){1, 0};
    dsdesc.DepthOrArraySize = 1;
    dsdesc.MipLevels = 1;

    D3D12_CLEAR_VALUE cv { .Format = DXGI_FORMAT_D24_UNORM_S8_UINT, .DepthStencil = {.Depth = 1.f, .Stencil = 0} };

    CD3DX12_HEAP_PROPERTIES hp(D3D12_HEAP_TYPE_DEFAULT);
    r = mStandardDevice->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &dsdesc, D3D12_RESOURCE_STATE_COMMON, &cv, IID_PPV_ARGS(&mDepthStencilBuffer));
    if(FAILED(r))
        throw std::exception("Failed to create a committed resource for depth_stencil!");

    mStandardDevice->CreateDepthStencilView(mDepthStencilBuffer.Get(), nullptr, GetDepthStencilView());

    CD3DX12_RESOURCE_BARRIER rbt = CD3DX12_RESOURCE_BARRIER::Transition(mDepthStencilBuffer.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    mCommandList6->ResourceBarrier(1, &rbt);

    D3D12_VIEWPORT viewport {};
    viewport.Width = static_cast<float>(mWindowData.width);
    viewport.Height = static_cast<float>(mWindowData.height);
    viewport.TopLeftX = 0.f;
    viewport.TopLeftY = 0.f;
    viewport.MinDepth = 0.f;
    viewport.MaxDepth = 1.f;

    mCommandList6->RSSetViewports(1, &viewport);
    // NO USE SCISSOR RECTANGLE, DON'T WANT IT.
}

void Aedon::ApplicationV1::CreateCommandObjects()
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

void Aedon::ApplicationV1::CreateSwapChain(IDXGIFactory6* pFactory) // I may have to accomodate the fact that swapchain object has to be reconstructible at runtime.
{
    assert(pFactory && "Passed factory object is NULL for ApplicationV1::CreateSwapChain()!");

    DXGI_SWAP_CHAIN_DESC1 sdesc1 {};
    sdesc1.Width = mWindowData.width;
    sdesc1.Height = mWindowData.height;

    sdesc1.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sdesc1.Format = mSwapChainAppDesc.format;
    sdesc1.BufferCount = SwapChainAppDesc::bufferCount;
    
    sdesc1.SampleDesc.Count = 1;
    sdesc1.SampleDesc.Quality = 0;
    
    sdesc1.Scaling = DXGI_SCALING_NONE;
    sdesc1.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sdesc1.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    sdesc1.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    ComPtr<IDXGISwapChain1> querySwapChain1;
    if(FAILED(pFactory->CreateSwapChainForHwnd(mCommandQueue.Get(), mWindowData.handle, &sdesc1, nullptr, nullptr, querySwapChain1.GetAddressOf())))
        throw std::exception("Failed to create IDXGISwapChain1 interface for HWND!");
    
    if(FAILED(querySwapChain1->QueryInterface(__uuidof(IDXGISwapChain4), reinterpret_cast<void**>(mSwapChain4.ReleaseAndGetAddressOf()))))
        throw std::exception("Failed to query IDXGISwapChain4 interface!");
    
}