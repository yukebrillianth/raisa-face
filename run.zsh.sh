#!/usr/bin/env zsh

. ./install/setup.zsh 
export ROS_LOCALHOST_ONLY=0
export ROS_DOMAIN_ID=30
export DISPLAY=:0

ros2 launch ros2_utils all.launch.py 