// @Precompiled header;
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

#if defined(CreateWindow) // windows.h createWindow undef, use ExW version;
#undef CreateWindow
#endif

#include <wrl.h> // ComPtr;

// @Direct3D 12
// DirectX headers, not Windows SDK. Must come before any other SDK calls;
#include <directx/d3d12.h>
#include <directx/d3dx12.h>

#include <dxgi1_6.h>
#include <DirectXMath.h>

#if defined (_DEBUG)
#include <dxgidebug.h>
#endif

// @STL
#include <algorithm>
#include <memory>
#include <vector>
#include <cstdint>