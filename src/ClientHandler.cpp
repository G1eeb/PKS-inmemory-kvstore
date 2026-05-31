#include "ClientHandler.h"
#include "Commands.h"
#include <sys/socket.h>
#include <unistd.h>
#include <memory>

ClientHandler::ClientHandler(int socket_fd, Storage& storage)
    : socket_fd_(socket_fd), storage_(storage) {}

void ClientHandler::sendResponse(const std::string& msg) {
    std::string response = msg + "\r\n";
    send(socket_fd_, response.c_str(), response.size(), 0);
}

void ClientHandler::handle() {
    char buf[4096];
    std::string leftover;

    while (true) {
        ssize_t n = recv(socket_fd_, buf, sizeof(buf), 0);
        if (n <= 0) break;

        leftover.append(buf, static_cast<size_t>(n));

        size_t pos;
        while ((pos = leftover.find('\n')) != std::string::npos) {
            std::string line = leftover.substr(0, pos);
            leftover.erase(0, pos + 1);

            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) continue;

            ParsedCommand cmd = Parser::parse(line);
            if (cmd.name.empty()) continue;

            if (cmd.name == "EXIT") {
                sendResponse("BYE");
                close(socket_fd_);
                return;
            }

            sendResponse(processCommand(cmd));
        }
    }

    if (transaction_.isActive()) {
        transaction_.rollback();
    }
    close(socket_fd_);
}

std::string ClientHandler::processCommand(const ParsedCommand& cmd) {
    if (cmd.name == "BEGIN") {
        if (transaction_.isActive()) return "ERR transaction already active";
        transaction_.begin();
        return "OK";
    }
    if (cmd.name == "COMMIT") {
        if (!transaction_.isActive()) return "ERR no active transaction";
        return transaction_.executeAll(storage_);
    }
    if (cmd.name == "ROLLBACK") {
        if (!transaction_.isActive()) return "ERR no active transaction";
        transaction_.rollback();
        return "OK";
    }
    if (cmd.name == "SET") {
        if (cmd.args.size() < 2) return "ERR wrong number of arguments for SET";
        if (transaction_.isActive()) {
            transaction_.enqueue(std::make_unique<SetCommand>(cmd.args[0], cmd.args[1]));
            return "QUEUED";
        }
        return storage_.set(cmd.args[0], cmd.args[1]);
    }
    if (cmd.name == "GET") {
        if (cmd.args.empty()) return "ERR wrong number of arguments for GET";
        if (transaction_.isActive()) {
            transaction_.enqueue(std::make_unique<GetCommand>(cmd.args[0]));
            return "QUEUED";
        }
        return storage_.get(cmd.args[0]);
    }
    if (cmd.name == "DEL") {
        if (cmd.args.empty()) return "ERR wrong number of arguments for DEL";
        if (transaction_.isActive()) {
            transaction_.enqueue(std::make_unique<DelCommand>(cmd.args[0]));
            return "QUEUED";
        }
        return storage_.del(cmd.args[0]);
    }
    if (cmd.name == "EXISTS") {
        if (cmd.args.empty()) return "ERR wrong number of arguments for EXISTS";
        if (transaction_.isActive()) {
            transaction_.enqueue(std::make_unique<ExistsCommand>(cmd.args[0]));
            return "QUEUED";
        }
        return storage_.exists(cmd.args[0]);
    }
    return "ERR unknown command '" + cmd.name + "'";
}
