cmake_minimum_required(VERSION 3.16)

# ccache 加速重编译（必须在 project() 之前设置）
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
    set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

# lld 加速链接
find_program(LLD_LINKER ld.lld)
if(LLD_LINKER)
    set(CMAKE_LINKER ${LLD_LINKER})
endif()

project(my_rb_tree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── clang-tidy ──────────────────────────────────────
option(ENABLE_CLANG_TIDY "Run clang-tidy with the compiler" OFF)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
    set(CMAKE_CXX_CLANG_TIDY
        ${CLANG_TIDY_EXE}
        --warnings-as-errors=*
    )
endif()

# ── 主目标 ──────────────────────────────────────────
add_executable(my_rb_tree
    src/main.cpp
)

target_include_directories(my_rb_tree PRIVATE
    include
    src
)

# ── GTest ───────────────────────────────────────────
option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    enable_testing()
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
    )

    # 防止 GoogleTest 覆盖默认的编译器/链接器设置 (Windows)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(rb_tree_tests
        tests/test_rb_tree.cpp
    )

    target_include_directories(rb_tree_tests PRIVATE
        include
    )

    target_link_libraries(rb_tree_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(rb_tree_tests)
endif()

# ── Google Benchmark ────────────────────────────────
option(BUILD_BENCHMARKS "Build benchmarks" ON)

if(BUILD_BENCHMARKS)
    include(FetchContent)

    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        v1.8.5
    )

    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(benchmark)

    add_executable(rb_tree_benchmarks
        benchmarks/bench_rb_tree.cpp
    )

    target_include_directories(rb_tree_benchmarks PRIVATE
        include
    )

    target_link_libraries(rb_tree_benchmarks PRIVATE benchmark::benchmark_main)
endif()

# ── Doxygen ─────────────────────────────────────────
option(BUILD_DOCS "Build documentation" ON)

if(BUILD_DOCS)
    find_package(Doxygen OPTIONAL_COMPONENTS dot)

    if(DOXYGEN_FOUND)
        set(DOXYGEN_IN  ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
        set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

        configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)

        add_custom_target(doc
            COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
        )
    else()
        message(STATUS "Doxygen not found — documentation target will not be available")
    endif()
endif()