#include "application/app.hpp"

#include <spdlog/spdlog.h>

#include <exception>

int main(int, char**)
{
    try {
        application::App app;
        app.Run();
    } catch (const std::exception& e) {
        spdlog::critical("{}", e.what());
        return 1;
    }
    return 0;
}
