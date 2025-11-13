/**
 * @file logger_helper.cpp
 * @author Yuke Brilliant Hestiavin (yukebrilliant@gmail.com)
 * @brief Logger helper class using spdlog for ROS2 applications
 * @version 0.1
 * @date 2024-11-13
 *
 * @copyright Copyright (c) 2024 Yuke Brilliant Hestiavin
 */

#include "ros2_utils/logger_helper.hpp"

LoggerHelper::LoggerHelper() {}

bool LoggerHelper::is_initialized()
{
    return _is_initialized;
}

bool LoggerHelper::init()
{
    if (_is_initialized)
    {
        return true;
    }

    if (spdlog::get("logger") != nullptr)
    {
        _logger = spdlog::get("logger");

        _is_initialized = true;
        return true;
    }

    _logger = spdlog::stdout_color_st("logger", spdlog::color_mode::always);
    _logger->set_pattern("\033[34m[%H:%M:%S.%e]\033[0m %^[%l]%$ %v");

    _is_initialized = true;
    return true;
}

std::string LoggerHelper::to_string(const char *fmt, va_list args)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return {};
    }

    va_list args_copy;
    va_copy(args_copy, args);
    const int size = std::vsnprintf(nullptr, 0, fmt, args_copy);
    va_end(args_copy);

    if (size <= 0)
    {
        return {};
    }

    std::string result(static_cast<std::size_t>(size) + 1, '\0');

    va_copy(args_copy, args);
    std::vsnprintf(result.data(), result.size(), fmt, args_copy);
    va_end(args_copy);

    result.resize(static_cast<std::size_t>(size));
    return result;
}

void LoggerHelper::debug(const char *fmt, ...)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return;
    }

    va_list args;
    va_start(args, fmt);
    std::string message = to_string(fmt, args);
    va_end(args);

    _logger->debug(message);
}

void LoggerHelper::info(const char *fmt, ...)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return;
    }

    va_list args;
    va_start(args, fmt);
    std::string message = to_string(fmt, args);
    va_end(args);

    _logger->info(message);
}

void LoggerHelper::warn(const char *fmt, ...)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return;
    }

    va_list args;
    va_start(args, fmt);
    std::string message = to_string(fmt, args);
    va_end(args);

    _logger->warn(message);
}

void LoggerHelper::error(const char *fmt, ...)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return;
    }

    va_list args;
    va_start(args, fmt);
    std::string message = to_string(fmt, args);
    va_end(args);

    _logger->error(message);
}

void LoggerHelper::fatal(const char *fmt, ...)
{
    if (!_is_initialized || fmt == nullptr)
    {
        return;
    }

    va_list args;
    va_start(args, fmt);
    std::string message = to_string(fmt, args);
    va_end(args);

    _logger->critical(message);
}