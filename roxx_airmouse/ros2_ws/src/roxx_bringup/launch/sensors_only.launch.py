"""Sensor-only bench bringup for calibration & rosbag2."""
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package="roxx_oakd_driver", executable="oakd_pipeline_node", output="screen"),
        Node(package="roxx_rplidar_driver", executable="rplidar_node", output="screen"),
        Node(package="roxx_optflow_tof", executable="optflow_tof_node", output="screen"),
    ])
