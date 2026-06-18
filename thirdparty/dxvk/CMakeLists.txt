# DXVK-Native vendor CMake
# Prebuilt binary vendored under lib/<ARCH_DIR>/
# Build-from-source path uses ExternalProject (requires Meson + glslangValidator)

option(DXVK_BUILD_FROM_SOURCE "Build DXVK from source via Meson (requires glslangValidator)" OFF)

if(DXVK_BUILD_FROM_SOURCE)
    include(ExternalProject)
    ExternalProject_Add(dxvk_native
        PREFIX ${CMAKE_CURRENT_BINARY_DIR}/dxvk_build
        GIT_REPOSITORY https://github.com/doitsujin/dxvk.git
        GIT_TAG v2.7.1
        GIT_SHALLOW TRUE
        GIT_SUBMODULES "include/vulkan" "include/spirv" "include/native/directx" "subprojects/libdisplay-info"
        CONFIGURE_COMMAND meson setup <BINARY_DIR>/meson-build
            --buildtype=release
            -Denable_d3d9=true -Denable_d3d10=false
            -Denable_d3d11=false -Denable_dxgi=false
            -Dnative_sdl2=enabled -Dnative_glfw=disabled
        BUILD_COMMAND ninja -C <BINARY_DIR>/meson-build src/d3d9/libdxvk_d3d9.so.0.20701
        INSTALL_COMMAND ${CMAKE_COMMAND} -E copy
            <BINARY_DIR>/meson-build/src/d3d9/libdxvk_d3d9.so.0.20701
            ${CMAKE_CURRENT_SOURCE_DIR}/lib/${DXVK_ARCH_DIR}/libdxvk_d3d9.so
        BUILD_BYPRODUCTS ${CMAKE_CURRENT_SOURCE_DIR}/lib/${DXVK_ARCH_DIR}/libdxvk_d3d9.so
    )
else()
    # Prebuilt binary path — arch directory names keyed off CMAKE_SYSTEM_PROCESSOR
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
        set(DXVK_ARCH_DIR "linux64")
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
        set(DXVK_ARCH_DIR "linux64")   # same layout; binary differs
    else()
        message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SYSTEM_PROCESSOR}")
    endif()

    set(DXVK_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib/${DXVK_ARCH_DIR})
    set(DXVK_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

    add_library(dxvk_d3d9 SHARED IMPORTED GLOBAL)
    set_target_properties(dxvk_d3d9 PROPERTIES
        IMPORTED_LOCATION ${DXVK_LIB_DIR}/libdxvk_d3d9.so
        INTERFACE_INCLUDE_DIRECTORIES ${DXVK_INCLUDE_DIR}
    )

    add_library(dxvk_headers INTERFACE)
    target_include_directories(dxvk_headers INTERFACE
        ${DXVK_INCLUDE_DIR}
        ${DXVK_INCLUDE_DIR}/directx
        ${DXVK_INCLUDE_DIR}/windows
    )
endif()
