"""This program defines a class of publishers that publish the linear velocity of the burger"""

import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TwistStamped


class Linear_vel_pub(Node):
    "the declaration of the publisher"
    def __init__(self):
        super().__init__('minimal_publisher')
        self.publisher_ = self.create_publisher(TwistStamped, '/cmd_vel', 10)
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)

    def timer_callback(self):
        "the response signal to the burger"
        msg = TwistStamped()
        msg.twist.linear.x = 0.2
        self.publisher_.publish(msg)
        self.get_logger().info(f'Publishing cmd_vel -> linear.x: {msg.twist.linear.x}')


def main(args=None):
    rclpy.init(args=args)

    minimal_publisher = Linear_vel_pub()

    rclpy.spin(minimal_publisher)

    minimal_publisher.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
