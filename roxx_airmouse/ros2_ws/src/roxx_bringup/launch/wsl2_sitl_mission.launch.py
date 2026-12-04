"""WSL2 + Gazebo Fortress SITL launch (ROS 2 Humble)."""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    use_sim_time = LaunchConfiguration("use_sim_time", default="true")
    return LaunchDescription([
        DeclareLaunchArgument("use_sim_time", default_value="true"),
        Node(package="roxx_arducopter_bridge", executable="arducopter_bridge_node", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_arducopter_bridge", executable="vision_pose_injector", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_optflow_tof", executable="optflow_tof_node", output="screen", parameters=[{"use_sim_time": use_sim_time, "use_sitl_bridge": True}]),
        Node(package="roxx_gtsam_align", executable="gtsam_pose_graph_node", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_marker_detector", executable="aruco_origin_anchor", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_marker_detector", executable="marker_detector_node", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_frontier_planner", executable="exploration_node", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
        Node(package="roxx_mission_manager", executable="mission_bt_client", output="screen", parameters=[{"use_sim_time": use_sim_time}]),
    ])
