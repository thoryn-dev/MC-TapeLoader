cmake_minimum_required(VERSION 3.16)
project(TapeLoader VERSION 1.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    #add_compile_options(-Wall -Wextra -Wpedantic)
    # Parameter -ldl -lpthread and -lm necessary for miniaudio library
    add_compile_options(-Wall -Wextra -Wpedantic -ldl -lpthread -lm)
endif()

add_executable(TapeLoader
    src/main.cpp
    src/AudioParser.cpp
    src/HexParser.cpp
    src/CmdLinePara.cpp
    src/Helper.cpp
)

# Makes the "include" folder known to all #include "..." calls
target_include_directories(TapeLoader PRIVATE include)

if(WIN32)
    target_link_libraries(TapeLoader PRIVATE winmm)
endif()

