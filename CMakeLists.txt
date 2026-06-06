
cmake
cmake_minimum_required(VERSION 3.10)

project(Benchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Основной бенчмарк (если нужен)
set(Benchmark_SRCS
    src/main.cpp
    src/Timer.cpp
    src/Timer.h
    src/Sorting.h
)

add_executable(Benchmark
    ${Benchmark_SRCS}
)

# Тесты
set(BenchmarkUT_SRCS
    tests/testMain.cpp
    src/Timer.cpp
    src/Timer.h
    src/Sorting.h
)

add_executable(BenchmarkUTRunner
    ${BenchmarkUT_SRCS}
)

# Включение оптимизаций для более точных замеров
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(BenchmarkUTRunner PRIVATE -O2 -DNDEBUG)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(BenchmarkUTRunner PRIVATE /O2)
endif()

