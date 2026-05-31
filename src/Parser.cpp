#include "Parser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

ParsedCommand Parser::parse(const std::string& line) {
    ParsedCommand result;
    std::istringstream iss(line);
    std::string token;
    bool first = true;

    while (iss >> token) {
        if (first) {
            std::transform(token.begin(), token.end(), token.begin(),
                           [](unsigned char c) { return std::toupper(c); });
            result.name = std::move(token);
            first = false;
        } else {
            result.args.push_back(std::move(token));
        }
    }
    return result;
}
