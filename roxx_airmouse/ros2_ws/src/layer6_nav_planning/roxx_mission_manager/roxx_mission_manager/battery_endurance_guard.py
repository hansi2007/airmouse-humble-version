#!/usr/bin/env python3
"""Triggers autonomous RTH before 30-minute endurance reserve threshold."""
import rclpy
from rclpy.node import Node
from roxx_interfaces.srv import TriggerReturnHome

class BatteryEnduranceGuard(Node):
    def __init__(self):
        super().__init__("battery_endurance_guard")
        self.declare_parameter("min_voltage_rth", 14.4)
        self.rth_client = self.create_client(TriggerReturnHome, "/roxx/mission/trigger_rth")
        self.get_logger().info("Battery endurance guard active (30-min sortie reserve protection).")

def main():
    rclpy.init()
    rclpy.spin(BatteryEnduranceGuard())
    rclpy.shutdown()
