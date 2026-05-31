#pragma once
#include <string>
#include <unordered_map>
#include <mutex>

class Storage {
public:
    std::string set(const std::string& key, const std::string& value);
    std::string get(const std::string& key);
    std::string del(const std::string& key);
    std::string exists(const std::string& key);

private:
    std::unordered_map<std::string, std::string> data_;
    std::mutex mutex_;
};
