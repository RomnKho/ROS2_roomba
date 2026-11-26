/**
 * @file    teleop_keyboard.cpp
 * @brief   Se crean nodos publicadores para que el 'tanque' se mueva
 * @author  Román Khomenko Khomenko
 **/

#include <chrono>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>          // Para las pairs
#include <unistd.h>         // UNISTD_FILENO
#include <poll.h>           // Funciones que no bloquean el programa para recibir datos por la terminal
#include <termios.h>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"

std::unordered_map<char,std::pair<float, float>> MOVE_KEYS = {
   {'w', {1.0, 0.0}},
   {'a', {0.0, 1.0}},
   {'s', {-1.0, 0.0}},
   {'d', {0.0, -1.0}},
   {' ', {0.0 , 0.0}} 
};

class roomba_teleop : public rclcpp::Node
{
    public:
        // Constructor
        roomba_teleop() : Node("roomba_teleop")
        {   
            // Declaro parámetros configurables
            linear_speed_ = this->declare_parameter("linear_speed", 10.0);
            angular_speed_ = this->declare_parameter("angular_speed", 2.0);

            // Creo el publicador para las ruedas
            cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::TwistStamped>("/cmd_vel_teleop", 10);

            // Variables para guardar el estado actual
            linear_ = 0.0;
            angular_ = 0.0;
        }
        
        void handle_key(char key)
        {
            auto i = MOVE_KEYS.find(key);

            if (i != MOVE_KEYS.end())
            {
                float lin = i->second.first;
                float ang = i->second.second;

                this->linear_ = lin * linear_speed_;
                this->angular_ = ang * angular_speed_;
            }
        }

        void publish_cmd_vel()
        {
            geometry_msgs::msg::TwistStamped msg = geometry_msgs::msg::TwistStamped();

            msg.header.frame_id = "base_footprint";
            msg.twist.linear.x = this->linear_;
            msg.twist.angular.z = this->angular_;
            
            this->cmd_vel_pub_->publish(msg);
        }

        std::string status()
        {
            std::string msg = "Linear: " + std::to_string(this->linear_) + "\tAngular: " + std::to_string(this->angular_) + "\n";
            return msg;
        }

    private:
        rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr cmd_vel_pub_;

        float linear_;
        float angular_;

        float linear_speed_;
        float angular_speed_;
};

// Devuelve la tecla pulsada o " " si no se pulsa nada en "timeout" segundos.
char read_key(float timeout)
{
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;      // sys.stdin
    pfd.events = POLLIN;        // POLLIN -> Hay datos que leer

    int timeout_ms = static_cast<int>(timeout*1000);

    // Espera timeout_ms 
    int ret = poll(&pfd, 1, timeout_ms);

    if(ret > 0 && (pfd.revents & POLLIN)) 
    {
        char c = '\0';

        if(read(STDIN_FILENO, &c, 1) == 1)
        {
            return c;
        }
    }

    return '\0';
}



int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<roomba_teleop>();

    struct termios old_settings;
    tcgetattr(STDIN_FILENO, &old_settings);

    struct termios new_settings = old_settings;
    new_settings.c_lflag &= ~(ICANON|ECHO); // c_lflag => Controla las funciones visuales y de interacción del controlador de terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);    // Terminal Control Set Attributes NOW

    try
    {
        while(rclcpp::ok())
        {
            char key = read_key(0.1);

            if (key != '\0')
            {
                node->handle_key(key);
            }

            node->publish_cmd_vel();
            // std::cout << node->status();
        }
    }
    catch(const std::exception& e)
    {
        RCLCPP_ERROR(node->get_logger(), "CTRL-C capturado: %s", e.what());
    }
    
    node->handle_key(' ');
    node->publish_cmd_vel();

    tcsetattr(STDIN_FILENO, TCSADRAIN, &old_settings); // La terminal vuelve a los antiguos ajustes al terminal todos los procesos
    
    rclcpp::shutdown();
    return 0;
}
