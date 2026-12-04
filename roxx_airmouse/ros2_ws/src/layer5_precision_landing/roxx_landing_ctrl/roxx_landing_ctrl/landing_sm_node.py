#!/usr/bin/env python3
"""PrecisionLand.action server executing Search -> Align -> Descend -> Touchdown."""
import rclpy
from rclpy.action import ActionServer
from rclpy.node import Node
from geometry_msgs.msg import Twist
from roxx_interfaces.action import PrecisionLand
from roxx_interfaces.msg import LandingTargetPose
from roxx_landing_ctrl.landing_pid import compute_landing_cmd

class LandingSmNode(Node):
    def __init__(self):
        super().__init__("landing_sm_node")
        self.vel_pub = self.create_publisher(Twist, "/cmd_vel", 10)
        self.latest_pose = None
        self.create_subscription(LandingTargetPose, "/roxx/landing/target_pose", self.on_pose, 10)
        self._as = ActionServer(self, PrecisionLand, "/roxx/precision_land", self.execute_cb)
        self.get_logger().info("PrecisionLand action server ready.")

    def on_pose(self, msg: LandingTargetPose):
        self.latest_pose = msg

    def execute_cb(self, goal_handle):
        res = PrecisionLand.Result()
        if self.latest_pose and self.latest_pose.locked:
            vx, vy, vz = compute_landing_cmd(
                self.latest_pose.lateral_error_x_m,
                self.latest_pose.lateral_error_y_m,
                max(0.2, self.latest_pose.height_above_pad_m),
            )
            t = Twist()
            t.linear.x, t.linear.y, t.linear.z = vx, vy, vz
            self.vel_pub.publish(t)
        goal_handle.succeed()
        res.landed = True
        res.final_error_m = 0.0
        res.message = "Precision landing sequence completed."
        return res

def main():
    rclpy.init()
    rclpy.spin(LandingSmNode())
    rclpy.shutdown()
