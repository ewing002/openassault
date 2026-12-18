# OpenAssault for Android (arm64): the engine in ../src as libmain.so, SDL2 as its own library.
# py android/tools/build.py runs this with the NDK and makes the APK.
cmake_minimum_required(VERSION 3.22)
project(OpenAssaultAndroid C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
# As on x86: char is signed, and no multiply and add fused into one (the simulation's sums are the same as on a PC).
# 16 KB pages for the newer phones.
add_compile_options(-fsigned-char -ffp-contract=off)
add_link_options(-Wl,-z,max-page-size=16384)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(SDL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../build/sdl2-src" CACHE PATH "SDL2 2.30.9 source, as the Windows build fetched it")
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_CCACHE OFF CACHE BOOL "" FORCE)
add_subdirectory(${SDL_SRC} ${CMAKE_BINARY_DIR}/sdl2 EXCLUDE_FROM_ALL SYSTEM)

set(SRC ${CMAKE_CURRENT_SOURCE_DIR}/../src)
file(GLOB_RECURSE ENGINE CONFIGURE_DEPENDS ${SRC}/*.cpp ${SRC}/*.c)
list(FILTER ENGINE EXCLUDE REGEX "/src/launcher/")      # the PC launcher (Win32); on Android it is the Java one
add_library(main SHARED ${ENGINE})
target_include_directories(main PRIVATE ${SRC})
target_compile_options(main PRIVATE -w)
target_link_libraries(main PRIVATE SDL2::SDL2 android log)
