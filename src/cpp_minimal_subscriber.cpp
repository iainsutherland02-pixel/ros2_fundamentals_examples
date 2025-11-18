/**
 * 
 * Description:
 *  Demonstrates the basics of subscribing within ros2 framework using C++
 *  The core functionality of this subscriber is to display output to the 
 *  terminal window when a message is received over a topic.
 * -----
 * Subscription Topics:
 *   String message
 *   /cpp_example_topic - std_msgs/String
 * -----
 * Publishing Topics:
 *   None
 * -----
 * Author: Iain Sutherland 
 * Date: 18th November, 2025
 */

 #include "rclcpp/rclcpp.hpp" // ros2 C++ Client Library
 #include "std_msgs/msg/string.hpp" // handling string messages

 using std::placeholders::_1; // placeholder for callback function

 class MinimalCppSubscriber : public rclcpp::Node
{
public:
    MinimalCppSubscriber() : Node("minimal_cpp_subscriber")
    {
        subscriber_ = create_subscription<std_msgs::msg::String>
        (
            "/cpp_example_topic",
            10,
            std::bind(
                &MinimalCppSubscriber::topicCallback,
                this,
                _1
            )
        );
    }

  void topicCallback(const std_msgs::msg::String & msg) const
  {
  RCLCPP_INFO_STREAM(get_logger(), "I heard:"<<msg.data.c_str());
  }

private:
  // member variables
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
 };

 int main(int argc, char * argv[])
 {
  rclcpp::init(argc, argv);

  auto minimal_cpp_subscriber_node = std::make_shared<MinimalCppSubscriber>();
  rclcpp::spin(minimal_cpp_subscriber_node);

  rclcpp::shutdown();

  return 0;
 }