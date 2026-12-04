"""Launch Gazebo Fortress + ros_gz_bridge + ROXX WSL2 SITL stack (ROS 2 Humble)."""
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.substitutions import FindPackageShare
from launch.substitutions import PathJoinSubstitution

def generate_launch_description():
    return LaunchDescription([
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource([
                PathJoinSubstitution([FindPackageShare("roxx_bringup"), "launch", "wsl2_sitl_mission.launch.py"])
            ])
        )
    ])
