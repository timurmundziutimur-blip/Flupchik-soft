cmake_minimum_required(VERSION 3.22.1)
project("flupchik_soft")

add_library(flupchik_soft SHARED native-lib.cpp)

find_package(OpenCV REQUIRED)
target_include_directories(flupchik_soft PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(flupchik_soft
    ${OpenCV_LIBS}
    android
    log
)
