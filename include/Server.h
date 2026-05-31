#pragma once
#include "Storage.h"

class Server {
public:
    explicit Server(int port);
    void run();

private:
    int port_;
    Storage storage_;
};
