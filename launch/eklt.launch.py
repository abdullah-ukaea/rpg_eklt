from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    tracks_file_txt = LaunchConfiguration("tracks_file_txt")
    verbosity = LaunchConfiguration("v")
    flagfile = PathJoinSubstitution([FindPackageShare("eklt"), "config", "eklt.conf"])

    return LaunchDescription([
        DeclareLaunchArgument("events_topic", default_value="/event_camera/events"),
        DeclareLaunchArgument("images_topic", default_value="/event_camera/image_raw"),
        DeclareLaunchArgument("tracks_file_txt", default_value=""),
        DeclareLaunchArgument("v", default_value="50"),
        Node(
            package="eklt",
            executable="eklt_node",
            name="tracker",
            output="screen",
            arguments=[
                ["--flagfile=", flagfile],
                ["--v=", verbosity],
                ["--tracks_file_txt=", tracks_file_txt],
            ],
            remappings=[
                ("events", LaunchConfiguration("events_topic")),
                ("images", LaunchConfiguration("images_topic")),
            ],
        ),
    ])
