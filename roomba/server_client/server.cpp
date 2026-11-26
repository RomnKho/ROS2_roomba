#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "roomba/srv/battery.hpp"

void smth(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const std::shared_ptr<roomba::srv::Battery::Request> request,
    std::shared_ptr<roomba::srv::Battery::Response> response,
    rclcpp::Node::SharedPtr node,
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_pub)
{   
    (void)request_header;
    geometry_msgs::msg::Twist msg;

    if(request->battery_per <= 15.0)
    {
        RCLCPP_INFO(node->get_logger(), "Battery inferior to 15%% stopping...");
        response->permit = false;
        msg.linear.x = 0.0;
        msg.linear.y = 0.0;
        msg.angular.z = 0.0;
        cmd_pub->publish(msg);
    }
    else
    {
        RCLCPP_INFO(node->get_logger(), "Battery OK, %.1lf", request->battery_per);
        response->permit = true;
    }
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>("battery_server");
    auto cmd_pub = node->create_publisher<geometry_msgs::msg::Twist>("battery_lock", 10);

    auto server = node->create_service<roomba::srv::Battery>("battery", 
            std::bind(&smth,
                std::placeholders::_1,
                std::placeholders::_2,
                std::placeholders::_3,
                node,
                cmd_pub));

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}   