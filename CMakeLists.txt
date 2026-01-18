cmake_minimum_required(VERSION 3.10)
project(uart_basic LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SystemC paths (installed earlier)
set(SYSTEMC_INCLUDE_DIR "/opt/systemc/include")
set(SYSTEMC_LIBRARY_DIR "/opt/systemc/lib")

# Create executable
add_executable(uart_basic
    src/main.cpp
    src/uart_tx.h
    src/uart_rx.h
)

# Include SystemC headers
target_include_directories(uart_basic
    PUBLIC ${SYSTEMC_INCLUDE_DIR}
)

# Link SystemC library path
target_link_directories(uart_basic
    PUBLIC ${SYSTEMC_LIBRARY_DIR}
)

# Link SystemC library
target_link_libraries(uart_basic
    PUBLIC systemc
)
