#include "DescriptorUtil.h"

#include <exception>

void Aedon::DescriptorHeapUtil::Init(ID3D12Device* pDevice, D3D12_DESCRIPTOR_HEAP_TYPE pType, UINT pCapacity)
{
    assert(pDevice && "Passed device object is NULL for DescriptorHeapUtil!");

    D3D12_DESCRIPTOR_HEAP_DESC desc {};
    desc.Type = pType;
    desc.NumDescriptors = pCapacity;
    desc.Flags = (pType == D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV || pType == D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER ?
        D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE);

    if(FAILED(pDevice->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&mHeap))))
        throw std::exception("Failed to create ID3D12DescriptorHeap interface!");

    mDescriptorSize = pDevice->GetDescriptorHandleIncrementSize(pType);
}

ID3D12DescriptorHeap* Aedon::DescriptorHeapUtil::GetHeap() const
{
    return mHeap.Get();
}

CD3DX12_CPU_DESCRIPTOR_HANDLE Aedon::DescriptorHeapUtil::GetCpuHandle(std::uint32_t idx)
{
    return CD3DX12_CPU_DESCRIPTOR_HANDLE(mHeap->GetCPUDescriptorHandleForHeapStart(), idx, mDescriptorSize);
}

CD3DX12_GPU_DESCRIPTOR_HANDLE Aedon::DescriptorHeapUtil::GetGpuHandle(std::uint32_t idx)
{
    return CD3DX12_GPU_DESCRIPTOR_HANDLE(mHeap->GetGPUDescriptorHandleForHeapStart(), idx, mDescriptorSize);
}
