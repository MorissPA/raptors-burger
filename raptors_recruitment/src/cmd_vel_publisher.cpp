#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"

using namespace std::chrono_literals;

class CmdVelPublisher : public rclcpp::Node
{
public:
  CmdVelPublisher()
  : Node("cmd_vel_publisher")
  {
    publisher_ = create_publisher<geometry_msgs::msg::TwistStamped>("/cmd_vel", 10);
    timer_ = create_wall_timer(100ms, std::bind(&CmdVelPublisher::timer_callback, this)); //trigger timer_callback() every 100ms

  }

private:
  void timer_callback() //send velocity commands to the robot
  {
    geometry_msgs::msg::TwistStamped msg;
    msg.header.stamp = now(); 
    msg.header.frame_id = "base_link";
    msg.twist.linear.x = 0.2;  //set the linear speed to 0.2 m/s
    msg.twist.angular.z = 0.0; 

    publisher_->publish(msg);
  }

  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  //run until ctrl + c
  rclcpp::spin(std::make_shared<CmdVelPublisher>());
  rclcpp::shutdown();
  return 0;
}
