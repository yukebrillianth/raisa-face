/**
 * @file logger_helper.hpp
 * @author Yuke Brilliant Hestiavin (yukebrilliant@gmail.com)
 * @brief Logger helper class using spdlog for ROS2 applications
 * @version 0.1
 * @date 2024-11-13
 *
 * @copyright Copyright (c) 2024 Yuke Brilliant Hestiavin
 */

#ifndef ROS2_UTILS__LOGGER_HELPER_HPP
#define ROS2_UTILS__LOGGER_HELPER_HPP

#include "rclcpp/rclcpp.hpp"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/spdlog.h"

class LoggerHelper
{
private:
    bool _is_initialized = false;

    std::shared_ptr<spdlog::logger> _logger;

public:
    LoggerHelper();

    bool is_initialized();

    bool init();

    std::string to_string(const char *fmt, va_list args);

    void debug(const char *fmt, ...);
    void info(const char *fmt, ...);
    void warn(const char *fmt, ...);
    void error(const char *fmt, ...);
    void fatal(const char *fmt, ...);
};

#endif // ROS2_UTILS__LOGGER_HELPER_HPP