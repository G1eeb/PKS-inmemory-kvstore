#pragma once
#include <string>
#include <vector>

struct ParsedCommand {
    std::string name;
    std::vector<std::string> args;
};

class Parser {
public:
    static ParsedCommand parse(const std::string& line);
};
