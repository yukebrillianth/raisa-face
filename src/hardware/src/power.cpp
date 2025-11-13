#include "hardware/power.hpp"
#include "scalarpunk_interfaces/srv/emotion_command.hpp"

PowerManager::PowerManager() : Node("power_manager_node")
{
    if (!logger.init())
    {
        RCLCPP_ERROR(this->get_logger(), "Failed to initialize logger");
        rclcpp::shutdown();
    }

    status_publisher = this->create_publisher<std_msgs::msg::String>("/power_status", 10);
    audio_command_publisher = this->create_publisher<std_msgs::msg::String>("/audio_command", 10);

    this->emotion_client = this->create_client<scalarpunk_interfaces::srv::EmotionCommand>("/robot_emotion_command");

    tim_routine = this->create_wall_timer(
        std::chrono::milliseconds(100),
        std::bind(&PowerManager::callback_routine, this));

    logger.info("PowerManager node initialized");
}

PowerManager::~PowerManager()
{
    logger.info("Shutting down PowerManager node");
}

void PowerManager::callback_routine()
{
    process_transmitter();
}

void PowerManager::process_transmitter()
{
    auto message = std_msgs::msg::String();

    // Get battery charging status
    bool is_charging = check_battery_charging();
    message.data = is_charging ? "charging" : "not_charging";
    status_publisher->publish(message);
}

bool PowerManager::check_battery_charging()
{
    ifstream statusFile("/sys/class/power_supply/BAT0/status");
    bool charging = false;
    if (statusFile.is_open())
    {
        string status;
        getline(statusFile, status);
        charging = (status != "discharging");
        statusFile.close();

        if (charging && !battery_charging)
        {
            // Publish audio command when charging starts
            auto audio_msg = std_msgs::msg::String();
            audio_msg.data = "charging";
            audio_command_publisher->publish(audio_msg);
            battery_charging = true;
            if (emotion_client->service_is_ready())
            {
                auto request = std::make_shared<scalarpunk_interfaces::srv::EmotionCommand::Request>();
                request->emotion = "charging";
                emotion_client->async_send_request(request);
            }
            else
            {
                logger.info("Emotion service not ready");
            }
            logger.info("Battery is charging");
            RCLCPP_INFO(this->get_logger(), "Battery is charging");
        }
        else if (!charging && battery_charging)
        {
            auto audio_msg = std_msgs::msg::String();
            audio_msg.data = "not_charging";
            audio_command_publisher->publish(audio_msg);
            if (emotion_client->service_is_ready())
            {
                auto request = std::make_shared<scalarpunk_interfaces::srv::EmotionCommand::Request>();
                request->emotion = "wakeup";
                emotion_client->async_send_request(request);
            }
            else
            {
                logger.info("Emotion service not ready");
            }
            battery_charging = false;
            logger.info("Battery is not charging");
            RCLCPP_INFO(this->get_logger(), "Battery is not charging");
        }
    }
    else
    {
        logger.error("Unable to open battery status file");
        return false;
    }
    return charging;
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto power_manager = std::make_shared<PowerManager>();

    rclcpp::executors::SingleThreadedExecutor executor;
    executor.add_node(power_manager);
    executor.spin();
    rclcpp::shutdown();

    return 0;
}