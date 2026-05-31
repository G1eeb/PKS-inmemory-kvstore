# Сначала ищем системно установленный GoogleTest (используется в Docker).
# Если не найден — скачиваем через FetchContent (используется локально).
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# Unit-тесты
add_executable(unit_tests
    test_storage.cpp
    test_transaction.cpp
    test_parser.cpp
)
target_link_libraries(unit_tests PRIVATE kvstore_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)

# Тестовые сценарии (отдельные мини-программы)
add_executable(scenario_basic       scenarios/scenario_basic.cpp)
add_executable(scenario_transaction scenarios/scenario_transaction.cpp)
add_executable(scenario_edge_cases  scenarios/scenario_edge_cases.cpp)

target_link_libraries(scenario_basic       PRIVATE kvstore_lib)
target_link_libraries(scenario_transaction PRIVATE kvstore_lib)
target_link_libraries(scenario_edge_cases  PRIVATE kvstore_lib)
