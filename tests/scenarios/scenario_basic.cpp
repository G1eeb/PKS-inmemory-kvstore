// Сценарий 1: базовые операции SET / GET / DEL / EXISTS
// Демонстрирует типичный жизненный цикл работы с хранилищем без транзакций.

#include <iostream>
#include <cassert>
#include "Storage.h"
#include "Parser.h"

static void check(const std::string& label, const std::string& got, const std::string& expected) {
    bool ok = (got == expected);
    std::cout << (ok ? "[OK]" : "[FAIL]") << " " << label
              << " => \"" << got << "\""
              << (ok ? "" : "  (expected \"" + expected + "\")")
              << "\n";
    assert(ok);
}

int main() {
    std::cout << "=== Сценарий 1: базовые операции ===\n\n";

    Storage storage;

    // Шаг 1: сохранение значений
    std::cout << "-- Шаг 1: SET --\n";
    check("SET name Alice",   storage.set("name", "Alice"),   "OK");
    check("SET age 20",       storage.set("age",  "20"),      "OK");
    check("SET city Moscow",  storage.set("city", "Moscow"),  "OK");

    // Шаг 2: чтение значений
    std::cout << "\n-- Шаг 2: GET --\n";
    check("GET name",    storage.get("name"),    "Alice");
    check("GET age",     storage.get("age"),     "20");
    check("GET city",    storage.get("city"),    "Moscow");
    check("GET missing", storage.get("missing"), "(nil)");

    // Шаг 3: перезапись
    std::cout << "\n-- Шаг 3: перезапись (SET age 21) --\n";
    check("SET age 21", storage.set("age", "21"), "OK");
    check("GET age",    storage.get("age"),        "21");

    // Шаг 4: проверка существования
    std::cout << "\n-- Шаг 4: EXISTS --\n";
    check("EXISTS name",    storage.exists("name"),    "1");
    check("EXISTS missing", storage.exists("missing"), "0");

    // Шаг 5: удаление
    std::cout << "\n-- Шаг 5: DEL --\n";
    check("DEL name",         storage.del("name"),    "1");
    check("GET name (после)", storage.get("name"),    "(nil)");
    check("EXISTS name",      storage.exists("name"), "0");
    check("DEL name повторно", storage.del("name"),   "0");

    std::cout << "\n=== Сценарий 1 пройден успешно ===\n";
    return 0;
}
