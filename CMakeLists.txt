cmake_minimum_required(VERSION 3.22)
project(jui C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Common compile definitions across targets
add_library(common_platform_config INTERFACE)
target_compile_definitions(common_platform_config INTERFACE
    $<$<PLATFORM_ID:Windows>:WIN32>
    $<$<PLATFORM_ID:Darwin>:MACOS>
    $<$<PLATFORM_ID:Linux>:LINUX>
    $<$<C_COMPILER_ID:MSVC>:_CRT_SECURE_NO_WARNINGS>
)

target_compile_options(common_platform_config INTERFACE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>>:-Wall -Wextra -Wpedantic>
    $<$<C_COMPILER_ID:MSVC>:/W4>
)

if(MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:C>:/std:c11>) # MSVC treats C99/C11 under /std:c11
else()
    add_compile_options($<$<COMPILE_LANGUAGE:C>:-std=c99>)
endif()

add_subdirectory(ext)

add_subdirectory(jui)
add_subdirectory(jui_sandbox)
