#include "Transaction.h"
#include "Storage.h"

bool Transaction::isActive() const {
    return active_;
}

void Transaction::begin() {
    active_ = true;
    commands_.clear();
}

std::string Transaction::executeAll(Storage& storage) {
    for (auto& cmd : commands_) {
        cmd->execute(storage);
    }
    commands_.clear();
    active_ = false;
    return "OK";
}

void Transaction::rollback() {
    commands_.clear();
    active_ = false;
}

void Transaction::enqueue(std::unique_ptr<ICommand> cmd) {
    commands_.push_back(std::move(cmd));
}
