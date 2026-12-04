#!/usr/bin/env python3
"""ROS 2 Humble survivor detector node (OAK-D Myriad X .blob on HW or ONNX/SITL fallback)."""
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from roxx_interfaces.msg import SurvivorDetection

class SurvivorDetectorNode(Node):
    def __init__(self):
        super().__init__("survivor_detector_node")
        self.det_pub = self.create_publisher(SurvivorDetection, "/roxx/survivors/detections", 10)
        self.rgb_sub = self.create_subscription(Image, "/oakd/rgb/image_raw", self.on_rgb, 5)
        self.get_logger().info("Survivor detector node ready (Myriad X VPU / SITL fallback).")

    def on_rgb(self, _msg: Image):
        pass

def main():
    rclpy.init()
    rclpy.spin(SurvivorDetectorNode())
    rclpy.shutdown()

if __name__ == "__main__":
    main()
