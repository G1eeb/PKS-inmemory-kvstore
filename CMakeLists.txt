cmake_minimum_required(VERSION 3.14)
project(kvstore)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Вся логика в библиотеке — переиспользуется основным бинарником и тестами
add_library(kvstore_lib
    src/Storage.cpp
    src/Transaction.cpp
    src/Parser.cpp
    src/Server.cpp
    src/ClientHandler.cpp
)
target_include_directories(kvstore_lib PUBLIC include)
target_link_libraries(kvstore_lib PUBLIC Threads::Threads)

# Основной исполняемый файл
add_executable(target_exec src/main.cpp)
target_link_libraries(target_exec PRIVATE kvstore_lib)

# Тесты
add_subdirectory(tests)
