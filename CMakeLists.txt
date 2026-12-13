cmake_minimum_required(VERSION 3.13)

project(Bricks C)

set(FREERTOS_SOURCES
    freertos/kenrel/tasks.c
    freertos/kenrel/queue.c
    freertos/kenrel/list.c
    freertos/portable/MemMang/heap_4.c
    freertos/portable/Posix/port.c)

add_library(freertos STATIC ${FREERTOS_SOURCES})
target_include_directories(freertos SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/kenrel/include
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/portable/Posix
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos/config)

find_package(Threads REQUIRED)
target_link_libraries(freertos Threads::Threads rt)

add_executable(bricks src/main.c)
target_link_libraries(bricks PRIVATE freertos)