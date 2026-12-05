cmake_minimum_required(VERSION 3.25)
project(unnameddx12 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# App related.
add_executable(unnameddx12 WIN32 src/main.cpp)
target_compile_definitions(unnameddx12 PRIVATE UNICODE _UNICODE NOMINMAX) # NOMINMAX calls for undefs in windows.h, windows.h doesn't even create min max;
target_compile_options(unnameddx12 PRIVATE /W4 /permissive- /utf-8)

target_link_libraries(unnameddx12 PRIVATE d3d12 dxgi dxguid) # all from Windows SDK
target_precompile_headers(unnameddx12 PRIVATE src/pch.h) # precompiled header a.k.a pch;

# D3DX12 helper library (d3dx12.h). Not part of the Windows SDK; it lives in
# Microsoft's DirectX-Headers repo, downloaded at configure time and pinned to a release.
include(FetchContent)
FetchContent_Declare(DirectX-Headers
    GIT_REPOSITORY https://github.com/microsoft/DirectX-Headers.git
    GIT_TAG        v1.721.2
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(DirectX-Headers)
target_link_libraries(unnameddx12 PRIVATE Microsoft::DirectX-Headers)

# Shaders, compiled at build time
# find_program(DXC_EXECUTABLE dxc
#     PATHS "${CMAKE_SOURCE_DIR}/tools/dxc/bin/x64"
#         "C:/Program Files (x86)/Windows Kits/10/bin/10.0.28000.0/x64"
# NO_DEFAULT_PATH REQUIRED)

# set(SHADER_SRC ${CMAKE_SOURCE_DIR}/shaders/Triangle.hlsl)
# set(SHADER_DIR ${CMAKE_BINARY_DIR}/bin/shaders)

# foreach(stage IN ITEMS VS PS)
#   string(TOLOWER ${stage} s)
#   set(out ${SHADER_DIR}/Triangle.${s}.cso)
#   add_custom_command(OUTPUT ${out}
#     COMMAND ${CMAKE_COMMAND} -E make_directory ${SHADER_DIR}
#     COMMAND ${DXC_EXECUTABLE} -T ${s}_6_6 -E ${stage}Main -Zi -Qembed_debug -Fo ${out} ${SHADER_SRC}
#     DEPENDS ${SHADER_SRC} VERBATIM)
#   list(APPEND SHADER_BINS ${out})
# endforeach()

# add_custom_target(shaders DEPENDS ${SHADER_BINS})
# add_dependencies(unnameddx12 shaders)