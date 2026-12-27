set(LIB_NAME CookEngine)

find_package(Vulkan REQUIRED)
include("${CMAKE_CURRENT_LIST_DIR}/cmake/Dependencies.cmake")

file(GLOB_RECURSE SRC_FILES LIST_DIRECTORIES false CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/*.c??)
file(GLOB_RECURSE HEADER_FILES LIST_DIRECTORIES false CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/*.h)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/src/renderer/shaders DESTINATION ${CMAKE_BINARY_DIR}/engine)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR}/engine)

add_library(${LIB_NAME} STATIC ${HEADER_FILES} ${SRC_FILES})

target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(${LIB_NAME} PUBLIC
   glm::glm
   glfw
   volk::volk
   Vulkan::Vulkan
   spdlog::spdlog
   assimp::assimp
   GPUOpen::VulkanMemoryAllocator
   Slang::Compiler
   EnTT::EnTT
   stb::stb)
