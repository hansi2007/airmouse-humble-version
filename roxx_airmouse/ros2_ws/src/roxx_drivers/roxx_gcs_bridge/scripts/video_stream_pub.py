#!/usr/bin/env python3
"""Compresses OAK-D RGB stream for low-bandwidth local-RF GCS preview."""
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image, CompressedImage

class VideoStreamPub(Node):
    def __init__(self):
        super().__init__("video_stream_pub")
        self.pub = self.create_publisher(CompressedImage, "/roxx/gcs/video/compressed", 5)
        self.sub = self.create_subscription(Image, "/oakd/rgb/image_raw", self.on_img, 5)
        self.get_logger().info("Local RF GCS video compressor ready.")

    def on_img(self, msg: Image):
        out = CompressedImage()
        out.header = msg.header
        out.format = "jpeg"
        self.pub.publish(out)

def main():
    rclpy.init()
    rclpy.spin(VideoStreamPub())
    rclpy.shutdown()

if __name__ == "__main__":
    main()
