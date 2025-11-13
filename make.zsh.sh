#!/usr/bin/env zsh

colcon build --symlink-install --executor parallel --parallel $(nproc)