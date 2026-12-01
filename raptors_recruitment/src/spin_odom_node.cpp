#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"

// Angular velocity around Z in rad/s
const double ANGVEL = 1.0;

/*
Makes the robot spin in place.
*/
class SpinOdomNode : public rclcpp::Node {
public:
  SpinOdomNode() : Node("spin_odom_node") {

    cmd_pub_ = create_publisher<geometry_msgs::msg::TwistStamped>("/cmd_vel", 10);

    timer_ = create_wall_timer(
      std::chrono::milliseconds(100), std::bind(&SpinOdomNode::send_command, this));

    RCLCPP_INFO(get_logger(), "Publishing angular velocity %.2f rad/s at 10 Hz", ANGVEL);
  }

private:
  void send_command() {
    geometry_msgs::msg::TwistStamped msg;
    msg.header.stamp = now();
    msg.twist.angular.z = ANGVEL;
    cmd_pub_->publish(msg);
  }

  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr cmd_pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};


int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SpinOdomNode>());
  rclcpp::shutdown();
  return 0;
}