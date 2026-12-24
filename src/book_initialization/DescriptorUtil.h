#pragma once

#include <directx/d3d12.h>
#include <directx/d3dx12.h>
#include <wrl.h>

#include <cstdint>

namespace Aedon
{

class DescriptorHeapUtil
{
private:
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> mHeap;
    UINT mDescriptorSize = 0;
public:
    ~DescriptorHeapUtil() = default;
    DescriptorHeapUtil() = default;

    void Init(ID3D12Device* pDevice, D3D12_DESCRIPTOR_HEAP_TYPE pType, UINT pCapacity);

    ID3D12DescriptorHeap* GetHeap() const;
    CD3DX12_CPU_DESCRIPTOR_HANDLE GetCpuHandle(std::uint32_t idx);
    CD3DX12_GPU_DESCRIPTOR_HANDLE GetGpuHandle(std::uint32_t idx);
};

}
