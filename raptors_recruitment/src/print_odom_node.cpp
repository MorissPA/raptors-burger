#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"

// Converts rad/s to RPM
const double ANGVELTORPM = 60.0 / (2.0 * M_PI);

/*
Subscribes to /odom and prints the measured angular velocity in RPM.
*/
class PrintOdomNode : public rclcpp::Node{
public:
  PrintOdomNode() : Node("print_odom_node") {

    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>("/odom", 10,
    std::bind(&PrintOdomNode::odom_callback, this, std::placeholders::_1));
  }

private:
  void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg) {
    double angular_z_rad_s = msg->twist.twist.angular.z;
    double rpm = angular_z_rad_s * ANGVELTORPM;

    RCLCPP_INFO(get_logger(), "Angular velocity: %.2f RPM", rpm);
  }

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;

};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PrintOdomNode>());
  rclcpp::shutdown();
  return 0;
}