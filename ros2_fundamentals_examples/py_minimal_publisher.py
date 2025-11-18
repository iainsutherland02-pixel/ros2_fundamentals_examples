#! /usr/bin/env python3 
# shebang to indicate the script should be run with python3 

"""
Description:
  This ROS2 node periodically publisjes "hello world" messages to a topic.

  --------------------------------
Publishing Topics:
  The channel containing the "hello world" messages
  /py_example_topic - std_msgs/String

Subscription Topics:
  None

Author: Iain Sutherland
Date: 18th November, 2025

"""
import rclpy # imports the ros2 client library for python
from rclpy.node import Node # import the node class, used ofr creating nodes.

from std_msgs.msg import String # imports String message type for ROS2

class MinimalPyPublisher(Node):
  """Create a minimal publisher node.
  """
  def __init__(self):
    """create a custom node class for publishing messages
    """
    # initialise the node with a name
    super().__init__('minimal_py_publisher')

    # create a publisher on the topic with a queue size of 10 messages
    self.publisher_1 = self.create_publisher(String, '/py_example_topic', 10)

    # create a timer with a period of 0.5 seconds to trigger publishing of message
    timer_period = 0.5
    self.timer = self.create_timer(timer_period, self.timer_callback)

    # initialise a counter variable for message content
    self.i = 0

  def timer_callback(self):
    """callback function executed periodically by the timer
    """
    # create a new string message
    msg = String()
    msg.data = 'hello world: %d' % self.i


    # publish the message you created above to a topic
    self.publisher_1.publish(msg)

    # log a message indicating the message has been published
    self.get_logger().info('Publishing: "%s"' % msg.data)

    self.i = self.i + 1

def main(args=None):
  """ main function to start the ros2 node
  
  Args:
    args (List, optional): command line arguments. default to none.
  
  """
  rclpy.init(args=args)

  # create an instance of the minimal publisher node
  minimal_py_publisher = MinimalPyPublisher()

  rclpy.spin(minimal_py_publisher)

  # destroy th enode explicitly
  minimal_py_publisher.destroy_node()

  # shutdown ros2 communication
  rclpy.shutdown()

if __name__ == '__main__':
  # execute the main function if the script is run directly
  main()