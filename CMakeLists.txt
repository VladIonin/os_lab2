project(os_lab2)

add_library(process_lib STATIC src/process_lib.cpp src/process_lib.h)

add_executable(os_lab2 src/main.cpp)

target_link_libraries(os_lab2 PRIVATE process_lib)