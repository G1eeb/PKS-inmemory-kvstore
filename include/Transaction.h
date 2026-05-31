#pragma once
#include "ICommand.h"
#include <vector>
#include <memory>
#include <string>

class Storage;

class Transaction {
public:
    bool isActive() const;
    void begin();
    std::string executeAll(Storage& storage);
    void rollback();
    void enqueue(std::unique_ptr<ICommand> cmd);

private:
    bool active_ = false;
    std::vector<std::unique_ptr<ICommand>> commands_;
};
