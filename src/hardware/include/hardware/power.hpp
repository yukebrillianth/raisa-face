#ifndef HARDWARE_POWER_HPP
#define HARDWARE_POWER_HPP

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "ros2_utils/logger_helper.hpp"
#include "scalarpunk_interfaces/srv/emotion_command.hpp"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class PowerManager : public rclcpp::Node
{
public:
    rclcpp::TimerBase::SharedPtr tim_routine;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr status_publisher;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr audio_command_publisher;
    rclcpp::Client<scalarpunk_interfaces::srv::EmotionCommand>::SharedPtr emotion_client;

    bool battery_charging = false;

    LoggerHelper logger;

    PowerManager();
    ~PowerManager();

    bool check_battery_charging();

    void callback_routine();

    void process_transmitter();
};

#endif // HARDWARE_POWER_HPP