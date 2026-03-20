cmake_minimum_required(VERSION 3.14)
project(DMAExecutionService CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dma_execution_service
    order.cpp
    risk_control.cpp
    execution_service.cpp
)

target_include_directories(dma_execution_service PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(example example.cpp)
target_link_libraries(example dma_execution_service)

# Enable warnings
if(MSVC)
    target_compile_options(dma_execution_service PRIVATE /W4)
else()
    target_compile_options(dma_execution_service PRIVATE -Wall -Wextra -pedantic)
endif()
