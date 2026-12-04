#!/usr/bin/env python3
"""11-state autonomous mission coordinator (DISARMED -> ... -> LANDED -> DISARMED)."""
import rclpy
from rclpy.node import Node
from roxx_interfaces.srv import SetMissionMode, TriggerReturnHome

STATES = [
    "DISARMED", "PREFLIGHT_CHECK", "READY", "AUTONOMOUS_ARMING",
    "TAKEOFF", "EXPLORATION", "SURVIVOR_DETECTION",
    "RETURN_TO_HOME", "PRECISION_LANDING", "LANDED",
]

class MissionBtClient(Node):
    def __init__(self):
        super().__init__("mission_bt_client")
        self.state = "DISARMED"
        self.mode_srv = self.create_service(SetMissionMode, "/roxx/mission/set_mode", self.on_set_mode)
        self.rth_srv = self.create_service(TriggerReturnHome, "/roxx/mission/trigger_rth", self.on_rth)
        self.get_logger().info("Mission BT client ready (state=DISARMED).")

    def on_set_mode(self, req, res):
        if req.requested_mode == SetMissionMode.Request.MODE_START_AUTONOMY:
            self.state = "PREFLIGHT_CHECK"
            res.accepted = True
        elif req.requested_mode == SetMissionMode.Request.MODE_ABORT:
            self.state = "RETURN_TO_HOME"
            res.accepted = True
        else:
            self.state = "DISARMED"
            res.accepted = True
        res.current_state = self.state
        res.message = f"Transitioned to {self.state}"
        return res

    def on_rth(self, req, res):
        self.state = "RETURN_TO_HOME"
        res.accepted = True
        res.message = f"RTH triggered: {req.reason}"
        return res

def main():
    rclpy.init()
    rclpy.spin(MissionBtClient())
    rclpy.shutdown()
