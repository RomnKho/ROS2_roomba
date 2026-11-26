## Proyecto de Roomba con ROS2 (simulación)

### Descripción
Proyecto en el que se simula con gazebo una roomba. 

### Paquetes
- roomba => Paquete principal que contiene la declaración del urdf de la roomba, su implementación de ros2_control y la simulación de gazebo. 

- roomba_teleop => Paquete que contiene el nodo que manda velocidades a un topic. 

### roomba

1. urdf: 
    - roomba.urdf.xacro: Contiene la descripción "física" de la roomba (tanto sus joints como sus links) para gazebo
    - roomba.ros2_control.xacro: Contiene las interfaces de estado (read) para los plugin y de comando (write) para los controladores
    - roomba.gazebo.xacro: Contiene el plugin de gazebo

2. server_client:
    - client.cpp: Contiene un nodo que le manda la batería de la roomba a un servidor y dependiendo de lo que responda este, la roomba tiene permitido moverse o no. Manda esta información por el topic /battery_lock
    - server.cpp: Contiene un nodo servidor que atiende a todos los clientes que son una roomba. Si la batería de una roomba es menor a 15%, este le envía que pare para que "recargue"
    - TODO: Moverse a la estación de carga

3. srv:
    - Battery.srv: Es el mensaje que mande el cliente al servidor

4. config: 
    - roomba_controllers.yaml: Contiene los controladores y las variables que los definen. En este caso están joint_state_broadcaster para publicar las variables definidas como interfaz de estado anteriormente y diff_drive_controller que calcula la velocidad de las ruedas para utilizar una dirección diferencial
    - twist_mux.yaml: Contiene los topics que va a multiplexar. Por /cmd_vel_teleop recibe los comandos mandados por el nodo de roomba_teleop y por /battery_lock recibe si la roomba puede moverse o no (std_msgs::msg::Bool)

5. src / include:
    - esp32_interface.cpp: TODO (En un futuro quiero hacer que se muevan motores irl como en la simulación)
    - esp32_interface.hpp: TODO

### roomba_teleop

1. src: 
    - roomba_teleop.cpp: Contiene el nodo que recibe teclas por linea de comando y lo traduce a velocidades que manda por el topic de /cmd_vel_teleop.
