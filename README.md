# 🧭 Autonomous Maze Solver Robot
[![Arduino](https://img.shields.io/badge/Platform-Arduino%20Mega-blue)](https://www.arduino.cc/) [![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)](https://isocpp.org/) [![Status](https://img.shields.io/badge/Status-Completed-green)]  

*EE4360 – Embedded Systems Design and Programming | Group Project*

---

## 🚀 Project Overview
This project presents an **autonomous maze-solving robot** capable of:  
- Exploring a structured maze with **two sections**  
- Computing and executing an **optimized shortest path**  
- Operating **reliably and repeatably** in real-world conditions  

The system follows a **modular embedded architecture**, integrating:  
- Real-time **sensor processing - 1 eight didgit IR Sensor Array, 3 ultrasonic sensors, 2 wheel Encoders**  
- **PID-controlled motor actuation**   

---
![Maze Solver Robot Prototype](robot_photo01.jpeg)  
*3D-printed chassis with sensor and motor integration.*
---

## 🧩 Features
- **Exploration Mode:** Maps the maze, records traversal decisions  
- **Optimized Execution Mode:** Follows the shortest path deterministically  
- **Robust Navigation:** Handles dead ends, loops, sensor noise, and stalls    

---

## 🔧 Technical Algorithm Flow

### 1️⃣ System Initialization
- Setup microcontroller peripherals (timers, interrupts, PWM)  
- Calibrate sensors and wheel encoders  
- Initialize PID and navigation thresholds  

### 2️⃣ Maze Exploration Mode
- Wall-following navigation using ultrasonic sensors  
- Encoder feedback for precise motion  
- Record decisions (left, right, straight, U-turn)  
- Detect section transitions using IR sensors  
- Handle dead ends, loops, and stalls  

### 3️⃣ Path Optimization
- Eliminate redundant moves and loops  
- Generate optimized shortest-path sequence  
- Store path in non-volatile memory  

### 4️⃣ Optimized Path Execution
- Execute path with encoder-based motion primitives  
- Maintain heading and speed via PID control  
- Engage line-following between 2 mazes

---

## 🛠️ Technologies & Tools
- **Microcontroller:** Arduino Mega  
- **Programming Language:** Embedded C/C++  
- **Sensors:** Ultrasonic distance, IR line sensors, wheel encoders  
- **Actuators:** DC motors with PID control  
- **Mechanical:** Chasis of laser cut using a solid work design  
- **Firmware:** Modular layers for sensing, motion control, navigation, and optimization  

---

## 🎯 Outcome
- Fully functional **physical prototype**  
- Demonstrated **robust maze navigation**  
- Validated modular firmware and sensor integration  

---

