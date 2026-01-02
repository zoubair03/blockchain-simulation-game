cmake_minimum_required(VERSION 3.10)
project(Raylib2DGame C)

set(CMAKE_C_STANDARD 99)

set(RAYLIB_INCLUDE_DIR "C:/msys64/mingw64/include")
set(RAYLIB_LIBRARY_DIR "C:/msys64/mingw64/lib")

include_directories(${RAYLIB_INCLUDE_DIR})
link_directories(${RAYLIB_LIBRARY_DIR})

add_executable(Raylib2DGame src/main.c
)

target_link_libraries(Raylib2DGame raylib opengl32 gdi32 winmm)
