if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)

# Use the compiler distributed with the Vulkan SDK, alongside the Vulkan loader.
get_filename_component(slang_library_dir "${Vulkan_LIBRARY}" DIRECTORY)
find_path(Slang_INCLUDE_DIR NAMES slang.h
    HINTS "${Vulkan_INCLUDE_DIR}" PATH_SUFFIXES slang NO_DEFAULT_PATH REQUIRED)
find_library(Slang_LIBRARY NAMES slang-compiler slang
    HINTS "${slang_library_dir}" NO_DEFAULT_PATH REQUIRED)
add_library(Slang::Compiler SHARED IMPORTED GLOBAL)
set_target_properties(Slang::Compiler PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${Slang_INCLUDE_DIR}")
if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(slang_bin_dir "${Vulkan_INCLUDE_DIR}/../Bin32")
    else()
        set(slang_bin_dir "${Vulkan_INCLUDE_DIR}/../Bin")
    endif()
    find_file(Slang_RUNTIME NAMES slang-compiler.dll slang.dll
        HINTS "${slang_bin_dir}" NO_DEFAULT_PATH REQUIRED)
    find_file(Slang_GLSLANG_RUNTIME NAMES slang-glslang.dll
        HINTS "${slang_bin_dir}" NO_DEFAULT_PATH REQUIRED)
    set_target_properties(Slang::Compiler PROPERTIES
        IMPORTED_IMPLIB "${Slang_LIBRARY}"
        IMPORTED_LOCATION "${Slang_RUNTIME}")
else()
    set_target_properties(Slang::Compiler PROPERTIES IMPORTED_LOCATION "${Slang_LIBRARY}")
endif()

function(cookengine_declare_dependency name repository revision sha256)
    FetchContent_Declare(${name}
        URL "https://codeload.github.com/${repository}/tar.gz/${revision}"
        URL_HASH "SHA256=${sha256}"
        DOWNLOAD_NAME "${name}.tar.gz"
        TLS_VERIFY ON)
endfunction()

# Keep the revisions previously pinned by the Git submodules.
cookengine_declare_dependency(glm g-truc/glm
    2d4c4b4dd31fde06cfffad7915c2b3006402322f
    88b37e4062402ee43475c598d0e08af875e532f8bb61bf4c843cce138512b8b7)
cookengine_declare_dependency(spdlog gabime/spdlog
    3335c380a08c5e0f5117a66622df6afdb3d74959
    f40294f42825de2d7620ee47d5deb75435035789d02405d1bf2caa2f7b73fc8b)
cookengine_declare_dependency(glfw glfw/glfw
    e7ea71be039836da3a98cea55ae5569cb5eb885c
    3373755d402531e6c1a395f53f2fbd6318ca5e067a79a72a59109b526c0b290a)
cookengine_declare_dependency(assimp assimp/assimp
    45898eee559371859ad0df20d229f78e2b01b83e
    be0e962b14a6165ac3e8e6d7327c823e9c293f16a26da8d593cd4ce47976973a)
cookengine_declare_dependency(vma GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator
    c788c52156f3ef7bc7ab769cb03c110a53ac8fcb
    7dacd2f5010f6e9c6a860d2767518b524c433912fcd38f8ff5681e6f40596c7a)
cookengine_declare_dependency(volk zeux/volk
    225628c0ccb33297102566e9d88fffd156fc6791
    d2e4228d071c3545bc552bc454c0f8cb43fee0c60b7a28ba438c6df85d22bc4a)
cookengine_declare_dependency(entt skypjack/entt
    4d3e11645b1356e2a765eb19ac92faea4e6dc748
    4e2e6e40da1b76d94861e5a12b9edd9583dbbe7fe17aa26b20e8f28035a8d586)
cookengine_declare_dependency(stb nothings/stb
    5c205738c191bcb0abc65c4febfa9bd25ff35234
    cfeab9f800961882d6d22ddf36e965523b33002f4f937de08321304c9ba72af3)

set(SPDLOG_NO_EXCEPTIONS ON CACHE BOOL "Build spdlog without exceptions" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "Build the GLFW documentation")
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "Build the Assimp tests")
set(ASSIMP_IGNORE_GIT_HASH ON)

if(WIN32)
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_WIN32_KHR)
endif()

FetchContent_MakeAvailable(glm spdlog glfw assimp vma volk entt stb)

add_library(stb INTERFACE)
add_library(stb::stb ALIAS stb)
target_include_directories(stb INTERFACE "${stb_SOURCE_DIR}")
