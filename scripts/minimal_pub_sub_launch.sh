#!/bin/bash

# Launch publisher and subscriber nodes with cleanup handling
cleanup() {
  echo "restarting ros 2 daemon to cleanup before shutting down all processes."
  ros2 daemon stop
  sleep 1
  ros2 daemon start
  echo "terminating all ros2 related rocesses..."
  kill 0
  exit
}

trap 'cleanup' SIGNT

# launch th epublisher node
ros2 run ros2_fundamentals_examples py_minimal_publisher.py &

sleep 2

# launch the subscriber node
ros2 run ros2_fundamentals_examples py_minimal_subscriber.py