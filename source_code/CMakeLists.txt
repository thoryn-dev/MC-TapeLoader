cmake_minimum_required(VERSION 3.16)
project(TapeLoader VERSION 1.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TapeLoader
    src/main.cpp
    src/AudioParser.cpp
    src/HexParser.cpp
    src/CmdLinePara.cpp
    src/Helper.cpp
)

if(MINGW)
    target_link_options(TapeLoader PRIVATE -static -static-libgcc -static-libstdc++)
    add_compile_options(/W4)
else()
    # Parameter -ldl -lpthread and -lm necessary for miniaudio library
    add_compile_options(-Wall -Wextra -Wpedantic -ldl -lpthread -lm)
endif()

# Makes the "include" folder known to all #include "..." calls
target_include_directories(TapeLoader PRIVATE include)

if(WIN32)
    target_link_libraries(TapeLoader PRIVATE winmm)
endif()

