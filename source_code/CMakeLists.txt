cmake_minimum_required(VERSION 3.16)
project(TapeLoader VERSION 1.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TapeLoader
    src/main.cpp
    src/AudioParser.cpp
    src/HexParser.cpp
    src/CmdLinePara.cpp
    src/Helper.cpp
    src/ConsoleOutput.cpp
    src/AudioCodec.cpp
    src/Profi5E.cpp
    src/MPF1.cpp
    src/KIM1.cpp
    src/LC80.cpp
    src/miniaudio_imp.cpp
)

# Makes the "include" folder known to all #include "..." calls
target_include_directories(TapeLoader PRIVATE include)

# Compiler warnings (GCC / Clang / MinGW vs. MSVC)
if(MSVC)
    target_compile_options(TapeLoader PRIVATE /W4)
else()
    target_compile_options(TapeLoader PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Platform-specific linking
if(MINGW)
    target_link_options(TapeLoader PRIVATE -static -static-libgcc -static-libstdc++)
endif()

if(WIN32)
    target_link_libraries(TapeLoader PRIVATE winmm)
else()
    # Libraries necessary for miniaudio on Linux/Unix
    target_link_libraries(TapeLoader PRIVATE dl pthread m)
endif()
