#include "Storage.h"

std::string Storage::set(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    data_[key] = value;
    return "OK";
}

std::string Storage::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = data_.find(key);
    if (it == data_.end()) return "(nil)";
    return it->second;
}

std::string Storage::del(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    return data_.erase(key) ? "1" : "0";
}

std::string Storage::exists(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    return data_.count(key) ? "1" : "0";
}
