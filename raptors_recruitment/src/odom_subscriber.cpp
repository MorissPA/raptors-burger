#include <memory>
#include <cmath>

#include "nav_msgs/msg/odometry.hpp"
#include "rclcpp/rclcpp.hpp"

class OdomSubscriber : public rclcpp::Node
{
public:
  OdomSubscriber()
  : Node("odom_subscriber")
  {
    subscription_ = create_subscription<nav_msgs::msg::Odometry>( //run odom_callback every time new odometry message arrives
      "/odom", 10, std::bind(&OdomSubscriber::odom_callback, this, std::placeholders::_1)); //store up to 10 msgs
  }
  private:
  void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
  {
    double vx = msg->twist.twist.linear.x;
    double vy = msg->twist.twist.linear.y;
    double linear_speed_ms = std::hypot(vx, vy); //calculate the speed in m/s
    double linear_speed_kmh = linear_speed_ms * 3.6; //calculate the km/h 

    RCLCPP_INFO(
      get_logger(), "Speed: %.3f km/h ", linear_speed_kmh //log the speed onto the console
    );
    
  }

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  //run until ctrl + c
  rclcpp::spin(std::make_shared<OdomSubscriber>());
  rclcpp::shutdown();
  return 0;
}
