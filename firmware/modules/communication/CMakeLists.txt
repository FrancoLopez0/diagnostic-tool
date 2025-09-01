set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(communication 
    communication.c
)

target_include_directories(communication PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(
    pico_stdlib
    )