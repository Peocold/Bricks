cmake_minimum_required(VERSION 3.13)

project(Bricks C)

set(FREERTOS_SOURCES
    freertos/kenrel/tasks.c
    freertos/kenrel/queue.c
    freertos/kenrel/list.c
    freertos/kenrel/timers.c
    freertos/portable/MemMang/heap_4.c
    freertos/portable/Posix/port.c
    freertos/portable/Posix/utils/wait_for_event.c)

set(BRICKS_SOURCES
    src/main.c
    src/ctrl.c
    src/input.c
    src/print.c
    src/hooks.c)

add_library(freertos STATIC ${FREERTOS_SOURCES})
target_include_directories(freertos SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/kenrel/include
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/portable/Posix
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/config
    ${CMAKE_CURRENT_SOURCE_DIR}/inc)

find_package(Threads REQUIRED)
target_link_libraries(freertos Threads::Threads rt)

add_executable(bricks ${BRICKS_SOURCES})
target_link_libraries(bricks PRIVATE freertos)