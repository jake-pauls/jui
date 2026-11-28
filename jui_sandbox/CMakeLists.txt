cmake_minimum_required(VERSION 3.22)
project(jui_sandbox C)

set(CMAKE_C_STANDARD 99)

add_executable(jui_sandbox
        src/main.c)

target_link_libraries(jui_sandbox PRIVATE common_platform_config jui SDL3::SDL3)

if(WIN32)
    add_custom_command(TARGET jui_sandbox POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:jui_sandbox>
            COMMAND_EXPAND_LISTS
        )
endif()
