
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "roomba/srv/battery.hpp"

using namespace std::chrono_literals;

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>("battery_client");
    
    auto client = node->create_client<roomba::srv::Battery>("battery");
    double bateria = 100.0;

    // Crea un temporizador que cada 5s envia una request al servidor
    auto timer = node->create_wall_timer(5s, [node, client, &bateria]() 
    {
        if (!client->service_is_ready()) 
        {
            RCLCPP_WARN(node->get_logger(), "Esperando al servidor battery...");
            return;
        }

        auto request = std::make_shared<roomba::srv::Battery::Request>();
        request->id = 0;
        request->battery_per = bateria;

        // Capturamos 'bateria' por valor para mostrar el dato exacto enviado en esta petición
        client->async_send_request(request,
            [node, bateria](rclcpp::Client<roomba::srv::Battery>::SharedFuture future) 
            {
                auto response = future.get();
                RCLCPP_INFO(node->get_logger(), "Bateria: %.1f%% -> Permit: %s",
                            bateria, response->permit ? "true" : "false");
            });

        if (bateria > 0.0) 
        {
            bateria -= 10.0;
        }
        else
        {
            bateria = 100.0;
        }
    });
        
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}