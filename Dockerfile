FROM ros:humble

RUN apt update && apt install -y \python3-colcon-common-extensions

WORKDIR /ros2_ws
