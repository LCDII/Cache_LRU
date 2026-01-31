cmake_minimum_required(VERSION 3.10)


set(PROJECT_NAME CacheLRU)
project(${PROJECT_NAME})


set(INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/include")


include_directories(${INCLUDE})

add_subdirectory(sample) 