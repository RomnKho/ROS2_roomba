
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "roomba/srv/battery.hpp"

using namespace std::chrono_literals;

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>("battery_client");

    // Creo el publicador que decide si se puede mover la roomba o no
    auto battery_lock_pub = node->create_publisher<std_msgs::msg::Bool>("battery_lock", 10); 
    
    auto client = node->create_client<roomba::srv::Battery>("battery");
    double cur_battery = 100.0;

    // Crea un temporizador que cada 5s envia una request al servidor
    auto timer = node->create_wall_timer(5s, [node, client, battery_lock_pub, &cur_battery]() 
    {
        if (!client->service_is_ready()) 
        {
            RCLCPP_WARN(node->get_logger(), "Esperando al servidor battery...");
            return;
        }

        auto request = std::make_shared<roomba::srv::Battery::Request>();
        request->id = 0;
        request->battery_per = cur_battery;

        // Capturamos 'bateria' por valor para mostrar el dato exacto enviado en esta petición
        client->async_send_request(request,
            [node, battery_lock_pub ,cur_battery](rclcpp::Client<roomba::srv::Battery>::SharedFuture future)
            {
                auto response = future.get();
                std_msgs::msg::Bool msg;

                if(response->permit)
                {
                    RCLCPP_INFO(node->get_logger(), "Battery OK, %.1lf%%", cur_battery);
                    msg.data = false;  // Tiene permiso a moverse => No se activa el lock
                } 
                else 
                {
                    RCLCPP_INFO(node->get_logger(), "Battery inferior to 15%% stopping... (%.1lf%%)", cur_battery);
                    msg.data = true;   // No tiene permiso a moverse => Se activa el lock
                }

                battery_lock_pub->publish(msg);
            });

        if (cur_battery > 0.0) cur_battery -= 10.0;
        else cur_battery = 100.0;
    });
        
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}