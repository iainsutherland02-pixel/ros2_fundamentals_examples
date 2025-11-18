/**
 * 
 * Description:
 *  demonstrates the basics of publishing within ros2 framework using C++
 *  the main functionality is to repeatedly send out a string message at a fixed frequency.
 * -----
 * Subscription Topics:
 *  None
 * -----
 * Publishing Topics:
 *  string message
 *  /cpp_example_topic - std_msgs/String
 * -----
 * Author: Iain Sutherland 
 * Date: 18th November, 2025
 */

 #include "rclcpp/rclcpp.hpp"  // ros2 C++ client library
 #include "std_msgs/msg/string.hpp" // sandard message type for strings

 using namespace std::chrono_literals; // handles time duration

 class MinimalCppPublisher : public rclcpp::Node
 {
  public:
    MinimalCppPublisher() : Node("minimal_cpp_publisher"), count_(0)
    {
      publisher_ = create_publisher<std_msgs::msg::String>(
        "/cpp_example_topic", 10);

      timer_ = create_wall_timer(500ms,
        std::bind(&MinimalCppPublisher::timerCallback, this));

      RCLCPP_INFO(get_logger(), "publishing at 2 Hz");
    }

    void timerCallback()
    {
      auto message = std_msgs::msg::String();
      message.data = std::string("Hello World ") + std::to_string(count_++);

      publisher_->publish(message);
    }
private:
    size_t count_; // keeps track of the number of messages published
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr
      publisher_; // the publisher object
    rclcpp::TimerBase::SharedPtr timer_; // this is our timer
 };

 int main(int argc, char* argv[])
 {
  rclcpp::init(argc, argv);
  
  auto minimal_cpp_publisher_node = std::make_shared<MinimalCppPublisher>();
  rclcpp::spin(minimal_cpp_publisher_node);
  
  rclcpp::shutdown();

  return 0;
 }