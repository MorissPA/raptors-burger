#include <chrono>
#include <cstddef>
#include <memory>

#include "geometry_msgs/msg/twist_stamped.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

/// Publishes a constant linear speed on /cmd_vel, collects the linear speed
/// reported on /odom and logs its average over every 5 second window.
class AvgSpeedNode : public rclcpp::Node
{
public:
  AvgSpeedNode()
  : Node("avg_speed_node")
  {
    cmd_vel_pub_ = create_publisher<geometry_msgs::msg::TwistStamped>("cmd_vel", 10);

    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "odom", 10,
      std::bind(&AvgSpeedNode::odom_callback, this, std::placeholders::_1));

    publish_timer_ = create_wall_timer(
      100ms, std::bind(&AvgSpeedNode::publish_cmd_vel, this));

    report_timer_ = create_wall_timer(
      5s, std::bind(&AvgSpeedNode::report_average, this));

    RCLCPP_INFO(get_logger(), "Publishing %.2f m/s on cmd_vel, averaging odom every 5 s",
      kLinearSpeed);
  }

private:
  /// Sends the constant forward speed command.
  void publish_cmd_vel()
  {
    geometry_msgs::msg::TwistStamped cmd;
    cmd.header.stamp = now();
    cmd.twist.linear.x = kLinearSpeed;
    cmd_vel_pub_->publish(cmd);
  }

  /// Accumulates the measured linear speed from every odometry message.
  void odom_callback(const nav_msgs::msg::Odometry & msg)
  {
    speed_sum_ += msg.twist.twist.linear.x;
    ++sample_count_;
  }

  /// Logs the average speed of the last window and starts a new one.
  void report_average()
  {
    if (sample_count_ == 0) {
      RCLCPP_WARN(get_logger(), "No odometry samples received in the last 5 s");
      return;
    }

    const double average = speed_sum_ / static_cast<double>(sample_count_);
    RCLCPP_INFO(get_logger(), "Average linear speed over last 5 s: %.4f m/s (%zu samples)",
      average, sample_count_);

    speed_sum_ = 0.0;
    sample_count_ = 0;
  }

  static constexpr double kLinearSpeed = 0.2;  // [m/s]

  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr cmd_vel_pub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::TimerBase::SharedPtr publish_timer_;
  rclcpp::TimerBase::SharedPtr report_timer_;

  double speed_sum_{0.0};         // sum of linear.x samples in the current window
  std::size_t sample_count_{0};   // number of samples in the current window
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AvgSpeedNode>());
  rclcpp::shutdown();
  return 0;
}
