# thermal-navigation

This package includes an implementation of testing the control api of px4

## Build
```
colcon build --packages-up-to px4_fixedwing
```

## Run Example
```
micro-ros-agent udp4 -p 8888
```
```
ros2 run px4_fixedwing example_mode_fw_attitude
```

## Formatting the code
To format the code, simply run the following
```
make format
```
