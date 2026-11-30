
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "roomba/srv/battery.hpp"

using namespace std::chrono_literals;

class ClientNode : public rclcpp::Node 
{
    public:
        ClientNode() : Node("ClientNode")
        {
            battery_lock_pub_ = this->create_publisher<std_msgs::msg::Bool>("battery_lock", 10);
            client_ = this->create_client<roomba::srv::Battery>("battery");

            // Creo el timer, con callback la función creada en private
            timer_ = this->create_wall_timer(5s, [this](){ this->timer_callback(); } );
        }

    private:
        // Publicador al twist_mux
        rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr battery_lock_pub_;

        // Cliente de la roomba (compr. batería)
        rclcpp::Client<roomba::srv::Battery>::SharedPtr client_;

        // Temporizador
        rclcpp::TimerBase::SharedPtr timer_;

        // Batería actual
        double cur_battery = 100.0;

        // Función de callback
        void timer_callback()
        {
            if (!client_->service_is_ready()) 
            {
                RCLCPP_WARN(this->get_logger(), "Esperando al servidor battery...");
                return;
            }

            auto request = std::make_shared<roomba::srv::Battery::Request>();
            request->id = 0;
            request->battery_per = cur_battery;

            // Capturamos 'bateria' por valor para mostrar el dato exacto enviado en esta petición
            client_->async_send_request(request,
                [this, request](rclcpp::Client<roomba::srv::Battery>::SharedFuture future)
                {
                    auto response = future.get();
                    std_msgs::msg::Bool msg;

                    if(response->permit)
                    {
                        RCLCPP_INFO(this->get_logger(), "Battery OK, %.1lf%%", request->battery_per);
                        msg.data = false;  // Tiene permiso a moverse => No se activa el lock
                    } 
                    else 
                    {
                        RCLCPP_INFO(this->get_logger(), "Battery inferior to 15%% stopping... (%.1lf%%)", request->battery_per);
                        msg.data = true;   // No tiene permiso a moverse => Se activa el lock
                    }

                    battery_lock_pub_->publish(msg);
                });

            if (cur_battery > 0.0) cur_battery -= 10.0;
            else cur_battery = 100.0;
        }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto client_node_ = std::make_shared<ClientNode>();
    rclcpp::spin(client_node_);
    rclcpp::shutdown();
    return 0;
}