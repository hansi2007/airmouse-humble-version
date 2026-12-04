"""Manual flight SLAM validation launch."""
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package="roxx_rplidar_driver", executable="rplidar_node", output="screen"),
        Node(package="roxx_lidar_odom", executable="lidar_odom_node", output="screen"),
        Node(package="roxx_gtsam_align", executable="gtsam_pose_graph_node", output="screen"),
    ])
