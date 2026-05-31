#pragma once
#include "ICommand.h"
#include "Storage.h"
#include <string>
#include <utility>

class SetCommand : public ICommand {
public:
    SetCommand(std::string key, std::string value)
        : key_(std::move(key)), value_(std::move(value)) {}

    std::string execute(Storage& storage) override {
        return storage.set(key_, value_);
    }

private:
    std::string key_;
    std::string value_;
};

class GetCommand : public ICommand {
public:
    explicit GetCommand(std::string key) : key_(std::move(key)) {}

    std::string execute(Storage& storage) override {
        return storage.get(key_);
    }

private:
    std::string key_;
};

class DelCommand : public ICommand {
public:
    explicit DelCommand(std::string key) : key_(std::move(key)) {}

    std::string execute(Storage& storage) override {
        return storage.del(key_);
    }

private:
    std::string key_;
};

class ExistsCommand : public ICommand {
public:
    explicit ExistsCommand(std::string key) : key_(std::move(key)) {}

    std::string execute(Storage& storage) override {
        return storage.exists(key_);
    }

private:
    std::string key_;
};
