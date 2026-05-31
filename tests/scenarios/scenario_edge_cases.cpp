// Сценарий 3: граничные случаи и корректность парсера
// Проверяет поведение при некорректных командах, пустом вводе,
// регистронезависимость команд и устойчивость хранилища.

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
    std::cout << "=== Сценарий 3: граничные случаи ===\n\n";

    Storage storage;

    // ── Этап 1: парсер — регистронезависимость команд ─────────────────────────
    std::cout << "-- Этап 1: парсер --\n";

    auto cmd1 = Parser::parse("set mykey myval");
    check("имя команды в верхнем регистре", cmd1.name, "SET");

    auto cmd2 = Parser::parse("gEt mykey");
    check("смешанный регистр приведён", cmd2.name, "GET");

    auto cmd3 = Parser::parse("BEGIN");
    assert(cmd3.args.empty());
    std::cout << "[OK] BEGIN без аргументов\n";

    auto cmd4 = Parser::parse("");
    assert(cmd4.name.empty());
    std::cout << "[OK] пустая строка => пустое имя\n";

    auto cmd5 = Parser::parse("   ");
    assert(cmd5.name.empty());
    std::cout << "[OK] строка из пробелов => пустое имя\n";

    auto cmd6 = Parser::parse("SET k v extra");
    assert(cmd6.args.size() == 3u);
    std::cout << "[OK] лишние аргументы собраны (" << cmd6.args.size() << " шт.)\n";

    // ── Этап 2: хранилище — граничные значения ────────────────────────────────
    std::cout << "\n-- Этап 2: граничные значения хранилища --\n";

    check("SET с пустым значением", storage.set("empty", ""), "OK");
    check("GET пустого значения",   storage.get("empty"),     "");
    check("EXISTS пустого значения", storage.exists("empty"), "1");

    check("GET несуществующего ключа", storage.get("no_such_key"), "(nil)");
    check("DEL несуществующего ключа", storage.del("no_such_key"), "0");
    check("EXISTS несуществующего ключа", storage.exists("no_such_key"), "0");

    // ── Этап 3: многократная перезапись ───────────────────────────────────────
    std::cout << "\n-- Этап 3: многократная перезапись --\n";

    storage.set("k", "v1");
    storage.set("k", "v2");
    storage.set("k", "v3");
    check("GET после трёх перезаписей", storage.get("k"), "v3");

    // ── Этап 4: удаление и повторное создание ─────────────────────────────────
    std::cout << "\n-- Этап 4: удаление и повторное создание --\n";

    storage.set("tmp", "hello");
    check("DEL tmp",                 storage.del("tmp"),    "1");
    check("DEL tmp повторно",        storage.del("tmp"),    "0");
    check("GET tmp после удаления",  storage.get("tmp"),    "(nil)");
    storage.set("tmp", "world");
    check("GET tmp после повторного SET", storage.get("tmp"), "world");

    // ── Этап 5: независимость ключей ──────────────────────────────────────────
    std::cout << "\n-- Этап 5: независимость ключей --\n";

    storage.set("a", "1");
    storage.set("b", "2");
    storage.set("c", "3");
    storage.del("b");
    check("GET a не затронут", storage.get("a"), "1");
    check("GET b удалён",      storage.get("b"), "(nil)");
    check("GET c не затронут", storage.get("c"), "3");

    std::cout << "\n=== Сценарий 3 пройден успешно ===\n";
    return 0;
}
