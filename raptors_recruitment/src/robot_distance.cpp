#include <chrono>
#include <cmath>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include "nav_msgs/msg/odometry.hpp"

using namespace std::chrono_literals;

class RobotDistance : public rclcpp::Node
{
public:
    RobotDistance() : Node("robot_distance")
    {
        //Publisher responsible for robot movement
        cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::TwistStamped>("/cmd_vel", 10);

        //Subscriber responsible for receiving robot position
        odom_subscriber_ =
            this->create_subscription<nav_msgs::msg::Odometry>(
                "/odom",
                10,
                std::bind(
                    &RobotDistance::odom_callback,
                    this,
                    std::placeholders::_1
                )
            );

        //Publish movement commands every 100 milliseconds
        timer_ = this->create_wall_timer(
            100ms,
            std::bind(&RobotDistance::publish_velocity, this)
        );

        RCLCPP_INFO(
            this->get_logger(),
            "Robot started!"
        );
    }

private:

    //Publish linear and angular velocity
    void publish_velocity()
    {
        geometry_msgs::msg::TwistStamped velocity;

        velocity.header.stamp = this->now();

        velocity.twist.linear.x = 0.2;
        velocity.twist.angular.z = 0.2;

        cmd_vel_publisher_->publish(velocity);
    }

    //Odometry data
    void odom_callback(
        const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        //Get current position
        const double x = msg->pose.pose.position.x;
        const double y = msg->pose.pose.position.y;

        //Calculate distance from start
        const double distance = std::sqrt(x * x + y * y);

        //Display current position and distance
        RCLCPP_INFO(
            this->get_logger(),
            "Position X: %.3f | Position Y: %.3f | Distance: %.3f m",
            x,
            y,
            distance
        );
    }

    rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr
        cmd_vel_publisher_;

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr
        odom_subscriber_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    rclcpp::spin(
        std::make_shared<RobotDistance>()
    );

    rclcpp::shutdown();

    return 0;
}
