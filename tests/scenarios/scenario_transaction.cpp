// Сценарий 2: транзакции BEGIN / COMMIT / ROLLBACK
// Демонстрирует атомарность транзакций и поведение QUEUED.

#include <iostream>
#include <cassert>
#include <memory>
#include "Storage.h"
#include "Transaction.h"
#include "Commands.h"

static void check(const std::string& label, const std::string& got, const std::string& expected) {
    bool ok = (got == expected);
    std::cout << (ok ? "[OK]" : "[FAIL]") << " " << label
              << " => \"" << got << "\""
              << (ok ? "" : "  (expected \"" + expected + "\")")
              << "\n";
    assert(ok);
}

int main() {
    std::cout << "=== Сценарий 2: транзакции ===\n\n";

    Storage storage;
    Transaction tx;

    // ── Этап 1: COMMIT — команды применяются ─────────────────────────────────
    std::cout << "-- Этап 1: BEGIN → несколько SET → COMMIT --\n";

    tx.begin();
    std::cout << "[OK] BEGIN\n";
    assert(tx.isActive());

    // Внутри транзакции команды накапливаются — storage ещё не изменён
    tx.enqueue(std::make_unique<SetCommand>("x", "10"));
    std::cout << "[OK] SET x 10 => QUEUED\n";
    check("storage до COMMIT: x = (nil)", storage.get("x"), "(nil)");

    tx.enqueue(std::make_unique<SetCommand>("y", "20"));
    std::cout << "[OK] SET y 20 => QUEUED\n";
    check("storage до COMMIT: y = (nil)", storage.get("y"), "(nil)");

    check("COMMIT", tx.executeAll(storage), "OK");
    assert(!tx.isActive());

    check("GET x после COMMIT", storage.get("x"), "10");
    check("GET y после COMMIT", storage.get("y"), "20");

    // ── Этап 2: ROLLBACK — команды отбрасываются ──────────────────────────────
    std::cout << "\n-- Этап 2: BEGIN → SET → ROLLBACK --\n";

    tx.begin();
    std::cout << "[OK] BEGIN\n";

    tx.enqueue(std::make_unique<SetCommand>("z", "999"));
    std::cout << "[OK] SET z 999 => QUEUED\n";
    check("storage до ROLLBACK: z = (nil)", storage.get("z"), "(nil)");

    tx.rollback();
    std::cout << "[OK] ROLLBACK\n";
    assert(!tx.isActive());

    check("GET z после ROLLBACK", storage.get("z"), "(nil)");
    check("GET x не затронут",    storage.get("x"), "10");

    // ── Этап 3: ROLLBACK при отключении клиента ───────────────────────────────
    std::cout << "\n-- Этап 3: имитация отключения клиента (авто-ROLLBACK) --\n";

    tx.begin();
    tx.enqueue(std::make_unique<SetCommand>("temp", "value"));
    std::cout << "[OK] SET temp value => QUEUED\n";

    // Клиент «отключился» — проверяем и откатываем
    if (tx.isActive()) {
        tx.rollback();
        std::cout << "[OK] авто-ROLLBACK при отключении\n";
    }
    check("GET temp после авто-ROLLBACK", storage.get("temp"), "(nil)");

    // ── Этап 4: DEL внутри транзакции ─────────────────────────────────────────
    std::cout << "\n-- Этап 4: DEL внутри транзакции --\n";

    tx.begin();
    tx.enqueue(std::make_unique<DelCommand>("x"));
    check("storage до COMMIT: x ещё есть", storage.get("x"), "10");
    tx.executeAll(storage);
    check("GET x после COMMIT с DEL", storage.get("x"), "(nil)");

    std::cout << "\n=== Сценарий 2 пройден успешно ===\n";
    return 0;
}
