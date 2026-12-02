cmake_minimum_required(VERSION 4.5)
project(iImaginate C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(COMMON_SOURCES
    src/main.c
    src/core/appState.c
    src/ui/ui.c
    src/ui/button.c
    src/internal/str.c
    src/platform/inputWrapper.c)

add_executable(iImaginate ${COMMON_SOURCES})

if(WIN32)
    target_sources(iImaginate PRIVATE 
        src/platform/win32/platform.c
        src/platform/win32/sysInput.c)
    target_link_libraries(iImaginate gdi32 user32 kernel32)
else()
    target_sources(iImaginate PRIVATE 
        src/platform/x11/platform.c
        src/platform/x11/sysInput.c
        src/platform/x11/gfx.c)
    find_package(X11 REQUIRED)
    target_link_libraries(iImaginate X11::X11)
endif()

target_compile_options(iImaginate PRIVATE -Wall -Wextra -Wshadow)
target_compile_definitions(iImaginate PRIVATE $<$<CONFIG:Debug>:DEBUG>)
target_compile_options(iImaginate PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
target_link_options(iImaginate PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
