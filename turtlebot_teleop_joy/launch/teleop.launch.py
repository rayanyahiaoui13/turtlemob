from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    scale_lin_arg = DeclareLaunchArgument('scale_linear', default_value='0.25')
    scale_ang_arg = DeclareLaunchArgument('scale_angular', default_value='1.0')

    joy_node = Node(
        package='joy_linux',
        executable='joy_linux_node',
        name='joy_linux_node'
    )

    teleop_node = Node(
        package='turtlebot_teleop_joy',
        executable='teleop_joy_node',
        name='turtlebot_teleop_joy_node',
        parameters=[{
            'scale_linear': LaunchConfiguration('scale_linear'),
            'scale_angular': LaunchConfiguration('scale_angular'),
        }],
        output='screen'
    )

    return LaunchDescription([
        scale_lin_arg,
        scale_ang_arg,
        joy_node,
        teleop_node,
    ])
