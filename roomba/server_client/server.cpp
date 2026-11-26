#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "roomba/srv/battery.hpp"

void smth(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const std::shared_ptr<roomba::srv::Battery::Request> request,
    std::shared_ptr<roomba::srv::Battery::Response> response
    )
{   
    (void)request_header;

    if(request->battery_per <= 15.0)
    {
        response->permit = false;   // No tiene permiso a moverse
    }
    else
    {
        response->permit = true;    // Tiene permiso a moverse
    }
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>("battery_server");

    auto server = node->create_service<roomba::srv::Battery>("battery", &smth);

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}   