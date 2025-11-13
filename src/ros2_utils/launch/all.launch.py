from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():

    hand_detection = Node(
        package='vision',
        executable='hand_detection.py',
        name='hand_detection_node',
        output='screen',
        parameters=[{'camera_device': '/dev/video0'}],
        respawn=True
    )

    face_ui = Node(
        package='scalarpunk',
        executable='scalarpunk',
        name='face_ui_node',
        output='screen',
        respawn=True
    )

    audio_command = Node(
        package='audio',
        executable='command.py',
        name='audio_command_node',
        output='screen',
        respawn=True
    )

    power_manager = Node(
        package='hardware',
        executable='power',
        name='power_manager_node',
        output='screen',
        respawn=True
    )

    return LaunchDescription([
        hand_detection,
        face_ui,
        audio_command,
        power_manager
    ])