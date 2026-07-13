#pragma once
#include <iostream>
#include <string_view>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace core {

enum class LogLevel : uint8_t {
    Info,
    Warning,
    Error
};

class Logger final {
public:
    Logger() = delete;

    static void Log(LogLevel level, std::string_view message) noexcept {
        std::cout << "[" << Timestamp() << "] " << Prefix(level) << " " << message << "\n";
    }

    static void Info(std::string_view message) noexcept { Log(LogLevel::Info, message); }
    static void Warning(std::string_view message) noexcept { Log(LogLevel::Warning, message); }
    static void Error(std::string_view message) noexcept { Log(LogLevel::Error, message); }

private:
    static std::string Timestamp() noexcept {
        const auto now = std::chrono::system_clock::now();
        const auto time = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};
        localtime_s(&tm, &time);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%H:%M:%S");
        return oss.str();
    }

    static const char* Prefix(LogLevel level) noexcept {
        switch (level) {
            case LogLevel::Info:    return "[+]";
            case LogLevel::Warning: return "[!]";
            case LogLevel::Error:   return "[-]";
            default:                return "[?]";
        }
    }
};

} // namespace core
