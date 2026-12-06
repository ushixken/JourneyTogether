cmake_minimum_required(VERSION 3.25)

project(Practice)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(Vulkan REQUIRED)

add_executable(Practice
    ./Source/main.cpp
    ./Source/Core/Application/Application.cpp
    ./Source/Core/Window/Window.cpp
    ./Source/Core/SDL/SDLContext.cpp
    ./Source/Core/Graphics/Vulkan/VulkanContext.cpp
)

target_include_directories(Practice
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

target_link_libraries(Practice
PRIVATE
    SDL3::SDL3
    Vulkan::Vulkan
)
