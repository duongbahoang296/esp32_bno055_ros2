# ESP32 BNO055 ROS2 Jazzy
ESP32-S3 reads data from a BNO055 IMU and publishes `sensor_msgs/Imu` to ROS2 Jazzy using microROS.

## Hardware
| BNO055 | ESP32-S3 |
| ------ | -------- |
| VIN    | 3.3V     |
| GND    | GND      |
| SDA    | GPIO 8   |
| SCL    | GPIO 9   |

I2C address:
```text
0x28
```

## Required Libraries
* micro_ros_arduino
* Adafruit BNO055
* Adafruit Unified Sensor

## Architecture
```text
BNO055
   │
ESP32-S3
   │
microROS
   │
/imu/data
   │
imu_tf_broadcaster
   │
TF
   │
RViz2
```

## Build
```bash
cd ~/ros2_ws

colcon build

source install/setup.bash
```

## Run microROS Agent
```bash
micro_ros_agent serial --dev /dev/ttyACM0
```

## Run TF Broadcaster
```bash
ros2 launch imu_tf_broadcaster imu_visualization.launch.py
```

## RViz
Fixed Frame:

```text
world
```

Add Displays:

```text
TF
Axes
```

## Topics
```text
/imu/data
/tf
/tf_static
```

## TF Tree
```text
world
 └── base_link
      └── imu_link
```

## Result
![RViz Demo](images/rviz_imu_demo.png)

## Future Work
* Open-loop Odometry
* IMU + Odometry Fusion
* EKF
* ArUco Localization
* SLAM
* Nav2

```
```
