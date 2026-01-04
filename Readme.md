# Differential Drive Robot – ESP32 + ROS 2 → YDLiDAR-based SLAM

This repository contains an **end-to-end mobile robotics project** where a differential drive robot is **teleoperated from a base laptop**, coordinated by a **Raspberry Pi**, and controlled at the low level by an **ESP32**.  
The final objective of the project is to achieve **2D LiDAR-based SLAM** using **wheel encoders, IMU, and a YDLiDAR sensor** within ROS 2.





---

## Component Responsibilities

### ESP32
- Real-time motor control  
- Encoder and IMU sensor acquisition  
- Odometry computation and sensor fusion  

### Raspberry Pi
- ROS 2 node execution  
- Serial bridge between ESP32 and ROS  
- LiDAR driver and data publication  

### Laptop
- Teleoperation  
- Visualization (RViz2)  
- SLAM and navigation (Nav2)  

---

## Current Capabilities

### ESP32 Firmware
- Quadrature wheel encoder handling using interrupts  
- PID-based wheel velocity control with left/right synchronization  
- MPU6050 IMU integration  
- Encoder + gyro **sensor fusion (complementary filter)**  
- Real-time pose estimation (`x`, `y`, `θ`) on the microcontroller  
- Deterministic serial protocol for MCU ↔ ROS communication  

### ROS 2 Stack
- Custom Python serial driver:
  - Converts `cmd_vel` → wheel angular velocities  
  - Publishes fused `nav_msgs/Odometry`  
  - Broadcasts `odom → base_link` TF  
- Teleoperation via keyboard or joystick  
- RViz2 visualization  
- YDLiDAR ROS 2 driver integration (in progress)  

---

## Teleoperation Workflow

1. **Laptop**
   - User sends velocity commands (`cmd_vel`)
   - Visualizes robot state and sensor data

2. **Raspberry Pi**
   - Runs ROS 2 nodes
   - Interfaces with YDLiDAR
   - Bridges ESP32 odometry to ROS topics

3. **ESP32**
   - Executes motor control loop
   - Performs encoder + IMU fusion
   - Streams odometry data to ROS




---

## Hardware Used

- ESP32  
- Raspberry Pi  
- DC motors with quadrature encoders  
- MPU6050 IMU  
- Motor driver  
- Differential drive chassis  
- **YDLIDAR (2D LiDAR sensor)**  

---

## Software Stack

- ESP32 Arduino framework (C++)
- ROS 2 (Humble / Iron compatible)
- Python (ROS 2 nodes)
- RViz2
- YDLIDAR X2 ROS 2 driver
- Serial communication over USB

---

## How to Run (High-Level)

### ESP32
1. Build and flash firmware from `firmware/`
2. Connect ESP32 to Raspberry Pi via USB

### Raspberry Pi

```bash
colcon build
source install/setup.bash
ros2 run arduino_driver arduino_driver
```

### Laptop

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard
rviz2
```

---

## SLAM Roadmap

- [ ] Integrate YDLiDAR scan data into ROS 2
- [ ] Fuse encoder + IMU using robot_localization EKF
- [ ] Run SLAM Toolbox / Cartographer
- [ ] Map generation and localization
- [ ] Nav2 autonomous navigation
- [ ] Sensor calibration and slip detection

---

## Project Goal

The goal of this project is to build a low-cost, SLAM-capable differential drive robot while gaining a deep understanding of the entire robotics stack:

- Low-level embedded control
- Sensor fusion and odometry
- ROS 2 communication and TF
- LiDAR-based mapping and navigation

This project prioritizes learning, transparency, and system-level understanding over black-box solutions.

---

## Status

**🚧 Work in progress**

Features and structure will evolve as SLAM and navigation are integrated.