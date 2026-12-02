#include <cstdio>
#include <cstring>
#include <memory>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

class KeyboardTeleop : public rclcpp::Node
{
public:
  KeyboardTeleop()
  : Node("turtlebot_teleop_joy_node")
  {
    this->declare_parameter<double>("scale_linear", 0.25);
    this->declare_parameter<double>("scale_angular", 1.0);

    scale_linear_ = this->get_parameter("scale_linear").as_double();
    scale_angular_ = this->get_parameter("scale_angular").as_double();

    pub_cmd_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    tcgetattr(STDIN_FILENO, &orig_termios_);
    struct termios raw = orig_termios_;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    RCLCPP_INFO(this->get_logger(), "=== Téléop Clavier Active ===");
    RCLCPP_INFO(this->get_logger(), "Flèches OU Z/Q/S/D : diriger | Espace : stop | 'x' : quitter");
  }

  ~KeyboardTeleop()
  {
    publish_twist(0.0, 0.0);
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios_);
  }

  void spin_keyboard()
  {
    while (rclcpp::ok()) {
      char buf[8] = {0};
      ssize_t n = read(STDIN_FILENO, buf, sizeof(buf) - 1);

      if (n > 0) {
        if (buf[0] == 'x' || buf[0] == 'X') {
          break;
        } else if (buf[0] == ' ') {
          publish_twist(0.0, 0.0);
        } else if (buf[0] == 'z' || buf[0] == 'Z' || buf[0] == 'w' || buf[0] == 'W') {
          publish_twist(scale_linear_, 0.0);
        } else if (buf[0] == 's' || buf[0] == 'S') {
          publish_twist(-scale_linear_, 0.0);
        } else if (buf[0] == 'q' || buf[0] == 'Q' || buf[0] == 'a' || buf[0] == 'A') {
          publish_twist(0.0, scale_angular_);
        } else if (buf[0] == 'd' || buf[0] == 'D') {
          publish_twist(0.0, -scale_angular_);
        } else if (n >= 3 && buf[0] == '\033' && buf[1] == '[') {
          if (buf[2] == 'A') {
            publish_twist(scale_linear_, 0.0);   // Haut
          } else if (buf[2] == 'B') {
            publish_twist(-scale_linear_, 0.0);  // Bas
          } else if (buf[2] == 'D') {
            publish_twist(0.0, scale_angular_);  // Gauche
          } else if (buf[2] == 'C') {
            publish_twist(0.0, -scale_angular_); // Droite
          }
        }
      }

      rclcpp::spin_some(this->get_node_base_interface());
      usleep(20000);  // 20 ms (50 Hz)
    }
  }

private:
  void publish_twist(double lin, double ang)
  {
    geometry_msgs::msg::Twist twist;
    twist.linear.x = lin;
    twist.angular.z = ang;
    pub_cmd_->publish(twist);
  }

  double scale_linear_;
  double scale_angular_;
  struct termios orig_termios_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_cmd_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<KeyboardTeleop>();
  node->spin_keyboard();
  rclcpp::shutdown();
  return 0;
}
