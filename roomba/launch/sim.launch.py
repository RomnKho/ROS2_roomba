#!/usr/bin/env python3


from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, RegisterEventHandler
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessExit
from launch.substitutions import Command, LaunchConfiguration, PathJoinSubstitution, PythonExpression
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    pkg_share = FindPackageShare('roomba')

    world = LaunchConfiguration('world')
    gui = LaunchConfiguration('gui')
    rviz = LaunchConfiguration('rviz')

    declare_args = [
        DeclareLaunchArgument('world', default_value=PathJoinSubstitution([pkg_share, 'world', 'world.sdf']),
                              description='Ruta absoluta al mundo de Gazebo'),
        DeclareLaunchArgument('gui', default_value='true', choices=['true', 'false'],
                              description='Abrir la ventana de Gazebo (false = solo servidor, más ligero)'),
        DeclareLaunchArgument('rviz', default_value='true', choices=['true', 'false'],
                              description='Abrir RViz'),
    ]

    robot_description = ParameterValue(
        Command(['xacro ', PathJoinSubstitution([pkg_share, 'urdf', 'roomba.urdf.xacro'])]),
        value_type=str
    )

    gazebo = IncludeLaunchDescription(
        PathJoinSubstitution([FindPackageShare('ros_gz_sim'), 'launch', 'gz_sim.launch.py']),
        launch_arguments={
            'gz_args': [world, ' -r -v 1', PythonExpression(["'' if '", gui, "' == 'true' else ' -s'"])],
            'on_exit_shutdown': 'true',
        }.items()
    )

    robot_state_publisher = Node(
        package='robot_state_publisher', 
        executable='robot_state_publisher', 
        parameters=[{'robot_description': robot_description, 'use_sim_time': True}], # Parámetros que le pasamos al nodo
        output='screen' 
    )   

    spawn_robot = Node(
        package='ros_gz_sim',
        executable='create',
        arguments=['-topic', 'robot_description', '-name', 'roomba', '-z', '0.01'],
        output='screen'
    )

    controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster', 'diff_drive_controller'], 
        output='screen'
    )

    start_controllers = RegisterEventHandler(
        OnProcessExit(target_action=spawn_robot, on_exit=[controller_spawner]))

    # 5. Reloj de Gazebo -> ROS.
    clock_bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    rviz_node = Node(
        package='rviz2',
        executable='rviz2',
        arguments=['-d', PathJoinSubstitution([pkg_share, 'rviz', 'roomba_sim.rviz'])],
        parameters=[{'use_sim_time': True}],
        condition=IfCondition(rviz)
    )

    server_node = Node(
        package='roomba',
        executable='battery_server',
        parameters=[{'use_sim_time': True}],
        output='screen'
    )

    client_node = Node(
        package='roomba',
        executable='battery_client',
        parameters=[{'use_sim_time': True}],
        output='screen'
    )

    twist_mux_node = Node(
        package='twist_mux',
        executable='twist_mux',
        parameters=[
            PathJoinSubstitution([pkg_share, 'config', 'twist_mux.yaml']),
            {'use_sim_time': True}
        ],
        remappings=[('/cmd_vel_out', '/diff_drive_controller/cmd_vel')],
        output='screen' 
    )

    return LaunchDescription(declare_args + [
        gazebo,
        robot_state_publisher,
        spawn_robot,
        start_controllers,
        clock_bridge,
        rviz_node,
        server_node,
        client_node,
        twist_mux_node
    ])
