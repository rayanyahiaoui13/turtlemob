from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    # Arguments de lancement (valeur par défaut = 2.0)
    scale_lin_arg = DeclareLaunchArgument(
        'scale_linear',
        default_value='2.0',
        description='Gain vitesse linéaire'
    )
    scale_ang_arg = DeclareLaunchArgument(
        'scale_angular',
        default_value='2.0',
        description='Gain vitesse angulaire'
    )

    turtlesim_node = Node(
        package='turtlesim',
        executable='turtlesim_node',
        name='turtlesim'
    )

    joy_node = Node(
        package='joy_linux',
        executable='joy_linux_node',
        name='joy_linux_node'
    )

    teleop_node = Node(
        package='my_teleop_joy',
        executable='my_teleop_joy_node',
        name='my_teleop_joy_node',
        parameters=[{
            'scale_linear': LaunchConfiguration('scale_linear'),
            'scale_angular': LaunchConfiguration('scale_angular'),
        }]
    )

    return LaunchDescription([
        scale_lin_arg,
        scale_ang_arg,
        turtlesim_node,
        joy_node,
        teleop_node,
    ])
