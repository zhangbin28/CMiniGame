cmake_minimum_required(VERSION 3.28)
project(CMiniGame VERSION 1.0)


# 2. 设置输出目录 (将编译好的程序放在 bin 文件夹)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../WeChatProject)

# Find OpenGL
if(NOT EMSCRIPTEN)
    find_package(OpenGL REQUIRED)
endif ()

# GLFW
if(NOT EMSCRIPTEN)
    set(GLFW_BUILD_DOCS OFF)
    set(GLFW_BUILD_EXAMPLES OFF)
    set(GLFW_BUILD_TESTS OFF)
    set(GLFW_INSTALL OFF)
    add_subdirectory(extern/glfw)
endif()

# GLAD
if(NOT EMSCRIPTEN)
    add_library(glad STATIC extern/glad/src/glad.c)
    target_include_directories(glad PUBLIC extern/glad/include)
endif()

add_executable(${PROJECT_NAME} main.cpp)

if(NOT EMSCRIPTEN)
    target_link_libraries(${PROJECT_NAME} opengl32 glad glfw)
endif ()


if(EMSCRIPTEN)
    # 调试信息
    # target_link_options(${PROJECT_NAME} PUBLIC "-g")
    target_link_options(${PROJECT_NAME} PUBLIC "-sUSE_GLFW=3")
    target_link_options(${PROJECT_NAME} PUBLIC "-sFULL_ES3=1")
    target_link_options(${PROJECT_NAME} PUBLIC "-sWASM=1")
    target_link_options(${PROJECT_NAME} PUBLIC "-sMODULARIZE=1")
    target_link_options(${PROJECT_NAME} PUBLIC "-sALLOW_MEMORY_GROWTH=1")
    target_link_options(${PROJECT_NAME} PUBLIC "-sEXPORTED_RUNTIME_METHODS=['GL']")
    target_link_options(${PROJECT_NAME} PUBLIC "-sEXPORT_NAME='createMyModule'")
    target_link_options(${PROJECT_NAME} PUBLIC "-O3")
    # target_link_options(${PROJECT_NAME} PUBLIC "--preload-file" "${CMAKE_SOURCE_DIR}/assets@/assets")
endif()


