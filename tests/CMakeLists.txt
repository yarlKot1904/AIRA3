include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(QuickSortTests QuickSortTests.cpp)

target_link_libraries(QuickSortTests PRIVATE
    QuickSort
    DynamicArrayHeaders
    GTest::gtest_main
)

include(GoogleTest)

gtest_add_tests(TARGET QuickSortTests)