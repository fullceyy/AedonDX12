#pragma once

#include <cstdint>
#include <string>

#include <directx/d3d12.h>
#include <windows.h>
#include <wrl.h>

namespace Aedon
{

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
    GodClass()
    {
        HRESULT r = E_FAIL; // an unspecified failure occurred during graphics initialization or rendering (E_FAIL)
        for(auto i = 0u; )
        D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&mDevice));
    }
};

}