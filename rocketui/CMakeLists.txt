project(rocketui_client)
cmake_minimum_required(VERSION 3.16)

set(SRCDIR "${CMAKE_CURRENT_SOURCE_DIR}/../")
set(CMAKE_MODULE_PATH ${SRCDIR}/cmake)
set(OUTBINDIR ${SRCDIR}/../game/bin)
set(OUTBINNAME "rocketui_client")

#dont need to build this when building dedicated server
if( DEDICATED )
    return()
endif()

include_directories(${SRCDIR}/thirdparty/RmlUi/Include)
include_directories(${SRCDIR}/public)
include_directories(${SRCDIR}/public/togl)
include_directories(${SRCDIR}/materialsystem)
include_directories(${SRCDIR}/vtf)

include(${CMAKE_MODULE_PATH}/detect_platform.cmake)
include(${CMAKE_MODULE_PATH}/source_dll_base.cmake)

target_sources(${OUTBINNAME} PRIVATE rocketuiimpl.cpp)
target_sources(${OUTBINNAME} PRIVATE rocketsystem.cpp)
target_sources(${OUTBINNAME} PRIVATE rocketfilesystem.cpp)

#Custom Elements
target_sources(${OUTBINNAME} PRIVATE customelements/KisakConvarSetting.cpp)
target_sources(${OUTBINNAME} PRIVATE customelements/KisakURL.cpp)

#Engine render backend (D3D9 through DXVK-native)
target_sources(${OUTBINNAME} PRIVATE rocketrenderD3D9.cpp)

target_link_libraries(${OUTBINNAME} PRIVATE RmlCore RmlDebugger SDL2)
target_link_libraries(${OUTBINNAME} PRIVATE dxvk_d3d9)
target_link_libraries(${OUTBINNAME} PRIVATE
    libtier0_client libvstdlib_client tier1_client tier2_client tier3_client
    interfaces_client appframework_client mathlib_client
)
