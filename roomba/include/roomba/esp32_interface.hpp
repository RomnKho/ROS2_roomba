#ifndef ESP32_INTERFACE_HPP
#define ESP32_INTERFACE_HPP

#include <string>
#include <vector>

#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.h"
#include "rclcpp/macros.hpp"
#include "rclcpp_lifecycle/state.hpp"

namespace esp32_control
{
    // SystemInterface: un hardware con varios joints que tiene tanto
    // estados (lectura) como comandos (escritura)
    class esp32_hardware : public hardware_interface::SystemInterface
    {
        public: 
            RCLCPP_SHARED_PTR_DEFINITIONS(esp32_hardware);

            // ESe llama una vez al cargar el plugin. Recibe el contenido del bloque
            // <ros2_control> del URDF (joints, interfaces y <param>).
            // Aquí lees parámetros (puerto serie, baudrate, ...) y compruebas que
            // los joints tienen las interfaces esperadas. Aún NO se abre el hardware.
            hardware_interface::CallbackReturn on_init (const hardware_interface::HardwareInfo &info) override;

            // Devuelve las interfaces que el hardware PUBLICA (position y velocity
            // de cada rueda). El diff_drive_controller las lee para calcular la odometría.
            std::vector<hardware_interface::StateInterface> export_state_interfaces() override; 

            // Devuelve las interfaces que el hardware ACEPTA como órdenes (velocity
            // de cada rueda). El diff_drive_controller escribe aquí.
            std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

            // Estado "configured". Aquí abres el puerto serie / la conexión con la
            // ESP32 y reinicias los valores de estado y comando a 0.
            hardware_interface::CallbackReturn on_configure (const rclcpp_lifecycle::State &previous_state) override;

            // Estado "active". A partir de aquí empiezan a llamarse read() y write().
            // Aquí puedes mandar a la ESP32 un "arranca" y dejar comandos a 0.
            hardware_interface::CallbackReturn on_activate (const rclcpp_lifecycle::State &previous_state) override;

            // Estado "active". A partir de aquí empiezan a llamarse read() y write().
            // Aquí puedes mandar a la ESP32 un "arranca" y dejar comandos a 0.
            hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State &prevous_state) override;

            // Se llama en cada ciclo del controller_manager (tu update_rate: 50 Hz),
            // ANTES del controlador. Lee de la ESP32 la posición/velocidad de las
            // ruedas (encoders) y la guarda en los vectores de estado.
            hardware_interface::return_type read(const rclcpp::Time &time, const rclcpp::Duration &period) override;

            // Se llama en cada ciclo DESPUÉS del controlador. Coge las velocidades
            // pedidas (vectores de comando) y las envía a la ESP32.
            hardware_interface::return_type write(const rclcpp::Time &time, const rclcpp::Duration &period) override;

        private:

            std::string serial_port_;
            int baud_rate_{115200};
    }; // class esp32_hardware
} // namespace esp32_control


#endif // ESP32_INTERFACE_HPP