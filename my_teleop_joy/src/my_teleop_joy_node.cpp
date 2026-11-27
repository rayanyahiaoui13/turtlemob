#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"

class MyTeleopJoyNode : public rclcpp::Node
{
public:
  MyTeleopJoyNode()
  : Node("my_teleop_joy_node")
  {
    // 1. Déclaration des paramètres avec 2.0 par défaut
    this->declare_parameter<double>("scale_linear", 2.0);
    this->declare_parameter<double>("scale_angular", 2.0);

    // 2. Lecture des valeurs au démarrage du nœud
    scale_linear_ = this->get_parameter("scale_linear").as_double();
    scale_angular_ = this->get_parameter("scale_angular").as_double();

    RCLCPP_INFO(
      this->get_logger(),
      "Node démarré avec scale_linear=%.2f, scale_angular=%.2f",
      scale_linear_, scale_angular_);

    // 3. Publisher vers turtlesim et Subscriber vers /joy
    pub_cmd_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    sub_joy_ = this->create_subscription<sensor_msgs::msg::Joy>(
      "/joy", 10,
      std::bind(&MyTeleopJoyNode::joy_callback, this, std::placeholders::_1));
  }

private:
  void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
  {
    // Sécurité pour éviter un segfault si le tableau axes est trop court
    if (msg->axes.size() < 2) {
      return;
    }

    geometry_msgs::msg::Twist twist;
    // Joystick gauche : axes[1] = Haut/Bas (avance), axes[0] = Gauche/Droite (rotation)
    twist.linear.x = scale_linear_ * msg->axes[1];
    twist.angular.z = scale_angular_ * msg->axes[0];

    pub_cmd_->publish(twist);
  }

  double scale_linear_;
  double scale_angular_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_cmd_;
  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr sub_joy_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyTeleopJoyNode>());
  rclcpp::shutdown();
  return 0;
}
