#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "roomba/srv/battery.hpp"

class ServerNode : public rclcpp::Node
{
    public:
        ServerNode() : rclcpp::Node("ServerNode")
        {
            server_ = this->create_service<roomba::srv::Battery>(
                "battery", 
                std::bind(&ServerNode::cb, this,
                std::placeholders::_1,
                std::placeholders::_2,
                std::placeholders::_3));
        }

    private:
        
        // Servidor para decidir si una roomba puede moverse
        rclcpp::Service<roomba::srv::Battery>::SharedPtr server_;

        // Función callback
        void cb(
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

};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto server_node_ = std::make_shared<ServerNode>();
    rclcpp::spin(server_node_);
    rclcpp::shutdown();
    return 0;
}   