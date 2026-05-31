#pragma once
#include <string>

class Storage;

class ICommand {
public:
    virtual std::string execute(Storage& storage) = 0;
    virtual ~ICommand() = default;
};
