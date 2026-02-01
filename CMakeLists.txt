cmake_minimum_required(VERSION 3.20)
project(ringbuf_i2c C)

set(CMAKE_C_STANDARD 11)

add_executable(ringbuf_demo
    src/main.c
    src/ringbuf.c
)

target_include_directories(ringbuf_demo PRIVATE include)

add_executable(ringbuf_tests
    tests/test_ringbuf.c
    src/ringbuf.c
)

target_include_directories(ringbuf_tests PRIVATE include)

add_executable(i2c_tests
    tests/test_i2c.c
    src/i2c_util.c
    src/i2c_mock.c
)

target_include_directories(i2c_tests PRIVATE include)
