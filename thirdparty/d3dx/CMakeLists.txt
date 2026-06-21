cmake_minimum_required(VERSION 3.16)
project(d3dx)

set(SRCDIR "${CMAKE_SOURCE_DIR}")
set(CMAKE_MODULE_PATH ${SRCDIR}/cmake)

include(${CMAKE_MODULE_PATH}/detect_platform.cmake)
include(${CMAKE_MODULE_PATH}/source_posix_base.cmake)

add_library(d3dx STATIC)
target_compile_options(d3dx PRIVATE -fPIC)

include_directories(
    "${SRCDIR}/public"
    "${SRCDIR}/public/togl"
    "${SRCDIR}/thirdparty/dxvk-native-1.9.2b/include/native/windows"
    "${SRCDIR}/thirdparty/dxvk-native-1.9.2b/include/native/directx"
    "${SRCDIR}/materialsystem"
    "${SRCDIR}/mathlib"
    "${SRCDIR}/tier1"
    "${SRCDIR}/tier0"
    "${SRCDIR}/tier2"
    "${SRCDIR}/vstdlib"
)

target_sources(d3dx PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/d3dxmath.cpp")
target_link_libraries(d3dx PRIVATE tier2_client libvstdlib_client mathlib_client libtier0_client tier1_client)
