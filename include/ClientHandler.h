#pragma once
#include "Storage.h"
#include "Transaction.h"
#include "Parser.h"

class ClientHandler {
public:
    ClientHandler(int socket_fd, Storage& storage);
    void handle();

private:
    int socket_fd_;
    Storage& storage_;
    Transaction transaction_;

    void sendResponse(const std::string& msg);
    std::string processCommand(const ParsedCommand& cmd);
};
