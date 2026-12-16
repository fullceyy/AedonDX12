#pragma once

#include <cstdint>
#include <string>

#include <directx/d3d12.h>
#include <windows.h>
#include <wrl.h>

namespace Aedon
{
// Book version:

// [] Create the ID3D12Device using the D3D12CreateDevice function.
// [] Create an ID3D12Fence object.
// [] Create the command queue, command list allocator, and main command list.
// [] Describe and create the swap chain.
// [] Create the descriptor heaps the application requires.
// [] Resize the back buffer and create a render target view to the back buffer.
// [] Create the depth/stencil buffer and its associated depth/stencil view.
// [] Set the viewport and scissor rectangles. 
class GodClass
{
private:
    template <typename T>
    using ComPtr = Microsoft::WRL::ComPtr<T>;

    ComPtr<ID3D12Device> mDevice;
    ComPtr<ID3D12Fence> mFence;

    ComPtr<ID3D12CommandQueue> mCmdQ;
    ComPtr<ID3D12CommandAllocator> mCmdAlloc;
    ComPtr<ID3D12CommandList> mCmdList;
public:
    ~GodClass()
    {
    }

    GodClass()
    {
        HRESULT r = E_FAIL; // an unspecified failure occurred during graphics initialization or rendering (E_FAIL)
        ComPtr<IDXGIFactory6> dxgiFactory; // gpu choice + enumadpaters1 that skips software renderers.
        r = CreateDXGIFactory2(0, IID_PPV_ARGS(&dxgiFactory));
        if(FAILED(r))
            throw std::exception("Failed to create IDXGIFactory interface!");
        
        IDXGIAdapter1* adapter = nullptr;
        std::vector<IDXGIAdapter1*> adapterList;
        
        UINT loop_counter {0u};
        while(dxgiFactory->
            EnumAdapterByGpuPreference(loop_counter++, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter)) != DXGI_ERROR_NOT_FOUND)
        {
            DXGI_ADAPTER_DESC1 desc {};
            adapter->GetDesc1(&desc);

            std::wstring output = L"Adapter: ";
            output += desc.Description;
            output += L"\n";

            OutputDebugString(output.c_str());

            adapterList.emplace_back(adapter);
        }
        
        adapter = nullptr;


        r = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&mDevice)); // Query newer features, 11_0 makes sure it runs on everything.
        if(FAILED(r))
            throw std::exception("Failed to create ID3D12Device interface!");
    
        D3D_FEATURE_LEVEL levels[] =
        {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_12_0,
            D3D_FEATURE_LEVEL_12_1,
            D3D_FEATURE_LEVEL_12_2
        };

        D3D12_FEATURE_DATA_FEATURE_LEVELS fl {};
        fl.NumFeatureLevels = static_cast<UINT>(std::size(levels));
        fl.pFeatureLevelsRequested = levels;
        mDevice->CheckFeatureSupport(D3D12_FEATURE_FEATURE_LEVELS, &fl, sizeof(fl));
            
    }
};

}