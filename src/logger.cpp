#include "application.hpp"
#include "spdlog/spdlog.h"

namespace calculator
{

    ILogger& Logger::getInstance()
    {
        static Logger instance;
        return instance;
    }

    void Logger::info(const std::string& message)
    {
        spdlog::info(message);
    }

    void Logger::error(const std::string& message)
    {
        spdlog::error(message);
    }

    void Logger::warn(const std::string& message)
    {
        spdlog::warn(message);
    }

    void Logger::debug(const std::string& message)
    {
        spdlog::debug(message);
    }
}
