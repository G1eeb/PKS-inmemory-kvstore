# In-Memory Key-Value Server

Сетевой TCP-сервер, хранящий строковые пары ключ-значение в оперативной памяти.
Поддерживает текстовый протокол и транзакции (BEGIN/COMMIT/ROLLBACK).

## Требования

- CMake 3.14+
- Компилятор с поддержкой C++17 (GCC 7+, Clang 5+)
- Linux или macOS (POSIX sockets)
- Интернет при первой сборке (CMake скачает GoogleTest автоматически)

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

## Запуск

```bash
./build/target_exec <port>
```

Пример:

```bash
./build/target_exec 8080
```

## Подключение

```bash
telnet localhost 8080
# или
nc localhost 8080
```

## Команды

| Команда            | Описание                                      | Ответ                |
|--------------------|-----------------------------------------------|----------------------|
| `SET key value`    | Сохранить значение по ключу                   | `OK`                 |
| `GET key`          | Получить значение по ключу                    | значение или `(nil)` |
| `DEL key`          | Удалить ключ                                  | `1` или `0`          |
| `EXISTS key`       | Проверить наличие ключа                       | `1` или `0`          |
| `BEGIN`            | Начать транзакцию                             | `OK`                 |
| `COMMIT`           | Применить все команды транзакции              | `OK`                 |
| `ROLLBACK`         | Отменить транзакцию                           | `OK`                 |
| `EXIT`             | Завершить соединение                          | `BYE`                |

Внутри транзакции команды SET/GET/DEL/EXISTS возвращают `QUEUED` и выполняются атомарно при `COMMIT`.
При отключении клиента до `COMMIT` выполняется автоматический `ROLLBACK`.

## Пример сессии

```
SET name Alice
OK
GET name
Alice
DEL name
1
GET name
(nil)
BEGIN
OK
SET x 10
QUEUED
SET y 20
QUEUED
COMMIT
OK
GET x
10
EXIT
BYE
```

## Docker

### Сборка образа

```bash
docker build -t kvstore .
```

Во время сборки автоматически:
- компилируется весь проект
- запускаются все unit-тесты и сценарии
- в финальный образ попадает только бинарник (многостадийная сборка)

### Запуск контейнера

```bash
# Запуск на порту 8080 (по умолчанию)
docker run -p 8080:8080 kvstore

# Запуск на другом порту (аргумент командной строки)
docker run -p 9090:9090 kvstore 9090
```

### Подключение к запущенному контейнеру

```bash
nc localhost 8080
```

---

## Тестирование

Тесты находятся в директории `tests/` и собираются вместе с проектом.

### Unit-тесты (GoogleTest)

Покрывают все основные методы классов `Storage`, `Transaction` и `Parser`.

```bash
./build/tests/unit_tests
```

Для запуска конкретной группы тестов:

```bash
./build/tests/unit_tests --gtest_filter="StorageSet*"
./build/tests/unit_tests --gtest_filter="TransactionRollback*"
./build/tests/unit_tests --gtest_filter="ParserParse*"
```

### Тестовые сценарии

Отдельные мини-программы, демонстрирующие работу системы в конкретных ситуациях:

```bash
./build/tests/scenario_basic        # базовые операции SET/GET/DEL/EXISTS
./build/tests/scenario_transaction  # транзакции BEGIN/COMMIT/ROLLBACK
./build/tests/scenario_edge_cases   # граничные случаи и устойчивость парсера
```

## Архитектура

| Класс           | Роль                                                                          |
|-----------------|-------------------------------------------------------------------------------|
| `Storage`       | Хранит `unordered_map`, предоставляет методы set/get/del/exists с мьютексом   |
| `Transaction`   | Накапливает очередь `ICommand`, выполняет/сбрасывает её                       |
| `ICommand`      | Абстрактный интерфейс команды (паттерн Command)                               |
| `Commands`      | Конкретные команды: `SetCommand`, `GetCommand`, `DelCommand`, `ExistsCommand` |
| `Parser`        | Разбивает строку ввода на имя команды и аргументы                             |
| `Server`        | Принимает TCP-подключения, запускает поток для каждого клиента                |
| `ClientHandler` | Читает команды из сокета, маршрутизирует через Parser/Storage/Transaction     |

## Структура проекта

```
.
├── CMakeLists.txt
├── Dockerfile
├── .dockerignore
├── .gitignore
├── README.md
├── include/
│   ├── ICommand.h
│   ├── Commands.h
│   ├── Storage.h
│   ├── Transaction.h
│   ├── Parser.h
│   ├── ClientHandler.h
│   └── Server.h
├── src/
│   ├── main.cpp
│   ├── Storage.cpp
│   ├── Transaction.cpp
│   ├── Parser.cpp
│   ├── ClientHandler.cpp
│   └── Server.cpp
└── tests/
    ├── CMakeLists.txt
    ├── test_storage.cpp
    ├── test_transaction.cpp
    ├── test_parser.cpp
    └── scenarios/
        ├── scenario_basic.cpp
        ├── scenario_transaction.cpp
        └── scenario_edge_cases.cpp
```
