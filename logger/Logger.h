//
// Created by Volodymyr Avvakumov on 31.10.2025.
//

#ifndef GEOM_LOGGER_H
#define GEOM_LOGGER_H


// Logger.hpp
#pragma once
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <optional>

class Logger {
public:
    enum class OutputType { Console, File };

    // --- Налаштування ---
    static void setOutput(OutputType type) {
        std::lock_guard<std::mutex> lock(m_);
        output_ = type;
    }

    static void setLogFilePath(std::string path) {
        std::lock_guard<std::mutex> lock(m_);
        logFilePath_ = std::move(path);
    }

    // --- Методи логування (з автоматичною підстановкою файлу/функції/рядка) ---
    static void info (const std::string& message,
                      const char* file, const char* func, int line) {
        log("INFO", message, file, func, line, std::nullopt);
    }

    static void warn (const std::string& message,
                      const char* file, const char* func, int line) {
        log("WARN", message, file, func, line, std::nullopt);
    }

    static void error(const std::string& message,
                      const char* file, const char* func, int line) {
        log("ERROR", message, file, func, line, std::nullopt);
    }

    static void error(const std::string& message,
                      const std::exception& ex,
                      const char* file, const char* func, int line) {
        log("ERROR", message, file, func, line, std::string(ex.what()));
    }

private:
    static std::string nowTimestamp_() {
        using namespace std::chrono;
        const auto now = system_clock::now();
        const std::time_t t = system_clock::to_time_t(now);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    static void log(const char* level,
                    const std::string& message,
                    const char* file, const char* func, int line,
                    std::optional<std::string> optThrowable) {
        std::ostringstream oss;
        oss << "[" << nowTimestamp_() << "] "
            << "[" << level << "] "
            << "[" << file << ":" << func << ":" << line << "] "
            << message;
        const std::string entry = oss.str();

        std::lock_guard<std::mutex> lock(m_);
        switch (output_) {
            case OutputType::Console: {
                std::cout << entry << '\n';
                if (optThrowable) std::cout << *optThrowable << '\n';
                break;
            }
            case OutputType::File: {
                std::ofstream out(logFilePath_, std::ios::app);
                if (!out) {
                    std::cerr << "[LOGGER ERROR] Cannot open log file: "
                              << logFilePath_ << '\n';
                    std::cerr << entry << '\n';
                    if (optThrowable) std::cerr << *optThrowable << '\n';
                } else {
                    out << entry << '\n';
                    if (optThrowable) out << *optThrowable << '\n';
                }
                break;
            }
        }
    }

private:
    inline static OutputType output_ = OutputType::Console;
    inline static std::string logFilePath_ = "application.log";
    inline static std::mutex m_;
};

// --- Зручні макроси, щоб не писати __FILE__/__func__/__LINE__ вручну ---
#define LOG_INFO(msg)  ::Logger::info ((msg), __FILE__, __func__, __LINE__)
#define LOG_WARN(msg)  ::Logger::warn ((msg), __FILE__, __func__, __LINE__)
#define LOG_ERROR(msg) ::Logger::error((msg), __FILE__, __func__, __LINE__)
#define LOG_ERROR_EX(msg, ex) ::Logger::error((msg), (ex), __FILE__, __func__, __LINE__)



#endif //GEOM_LOGGER_H