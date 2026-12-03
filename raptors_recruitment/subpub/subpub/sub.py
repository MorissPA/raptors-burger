"""This program defines a subscriber class that listens to the /odom topic and responses at every 50th pack received."""

import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry


class Packs_count_sub(Node):
    "the declaration of the subscriber"
    def __init__(self):
        super().__init__('minimal_subscriber')
        self.subscription = self.create_subscription(
            Odometry,
            '/odom',
            self.listener_callback,
            10)
        self.counter = 0
        self.subscription

    def listener_callback(self, msg):
        "the response after 50th pack received"
        self.counter += 1
        if self.counter == 50:
            self.get_logger().info("Otrzymano równe 50 paczek danych!")
            self.counter = 0

def main(args=None):
    rclpy.init(args=args)

    sub = Packs_count_sub()

    rclpy.spin(sub)

    sub.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()
