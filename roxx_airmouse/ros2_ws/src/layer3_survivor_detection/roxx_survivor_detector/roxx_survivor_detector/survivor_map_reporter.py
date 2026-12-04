#!/usr/bin/env python3
"""[NEW] Deduplicates world (X,Y) survivor detections and logs GridBox report relative to (0,0,0)."""
import rclpy
from rclpy.node import Node
from roxx_interfaces.msg import SurvivorWorldXY
from roxx_survivor_detector.survivor_dedup import SurvivorSpatialDedup
from roxx_survivor_detector.grid_box_mapper import xy_to_grid_box

class SurvivorMapReporter(Node):
    def __init__(self):
        super().__init__("survivor_map_reporter")
        self.dedup = SurvivorSpatialDedup()
        self.sub = self.create_subscription(SurvivorWorldXY, "/roxx/survivors/world_xy", self.on_xy, 10)

    def on_xy(self, msg: SurvivorWorldXY):
        box = msg.grid_box_id or xy_to_grid_box(msg.world_x_m, msg.world_y_m)
        is_new, sid = self.dedup.add_observation(msg.world_x_m, msg.world_y_m, msg.confidence, box)
        if is_new:
            self.get_logger().info(f"[SURVIVOR #{sid}] (X={msg.world_x_m:.2f}, Y={msg.world_y_m:.2f}) {box}")

def main():
    rclpy.init()
    rclpy.spin(SurvivorMapReporter())
    rclpy.shutdown()

if __name__ == "__main__":
    main()
