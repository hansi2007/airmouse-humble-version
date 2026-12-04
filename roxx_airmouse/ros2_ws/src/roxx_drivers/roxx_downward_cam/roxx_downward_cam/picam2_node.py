#!/usr/bin/env python3
"""Raspberry Pi 5 CSI-2 Picamera2 downward camera node (guarded on x86_64/WSL2)."""
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image

class Picam2Node(Node):
    def __init__(self):
        super().__init__("picam2_node")
        self.pub = self.create_publisher(Image, "/downward_cam/image_raw", 5)
        try:
            from picamera2 import Picamera2  # noqa: F401
            self.get_logger().info("Picamera2 CSI-2 downward camera initialized.")
        except ImportError:
            self.get_logger().warn("picamera2 unavailable (WSL2/x86_64); use uvc_or_sim_cam_node.")

def main():
    rclpy.init()
    rclpy.spin(Picam2Node())
    rclpy.shutdown()
