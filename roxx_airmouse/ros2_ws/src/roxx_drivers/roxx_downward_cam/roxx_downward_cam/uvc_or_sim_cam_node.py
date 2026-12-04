#!/usr/bin/env python3
"""[HUMBLE/WSL2] Relay/fallback downward camera for Gazebo Fortress or USB UVC."""
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image

class UvcOrSimCamNode(Node):
    def __init__(self):
        super().__init__("uvc_or_sim_cam_node")
        self.pub = self.create_publisher(Image, "/downward_cam/image_raw", 5)
        self.sub = self.create_subscription(Image, "/sim/downward_cam/image_raw", self.pub.publish, 5)
        self.get_logger().info("[HUMBLE/WSL2] Downward camera SITL/UVC relay active.")

def main():
    rclpy.init()
    rclpy.spin(UvcOrSimCamNode())
    rclpy.shutdown()
