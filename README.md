# Line Following Robot using Arduino Mega and Color Sensor

This project was developed by **Muhammad Ali Mustafa**,  
BE Mechatronics Engineering graduate from the College of Electrical and Mechanical Engineering (CEME), NUST.

## Project Overview
This project implements a line-following robot using front IR sensors for alignment, middle sensors for junction detection, and a TCS3200 color sensor for color-based decision making. The robot performs predefined turns at specific junction counts and detects blue color at selected points on the path.

## Features
- Line following using IR sensors
- Junction counting using middle sensors
- Conditional turning logic based on junction number
- Blue color detection using TCS3200 sensor
- PWM-based motor speed control
- Fully logic-driven navigation strategy

## Code Structure
The code has been refactored into a modular structure for better maintainability:
- `line_following_robot.ino`: The main entry point and loop logic.
- `Config.h`: Contains all pin definitions and configuration constants.
- `MotorController.h/.cpp`: Handles all motor movements (forward, backward, turn, steer).
- `ColorSensor.h/.cpp`: Handles TCS3200 sensor reading and logic (including "isBlue" check).

## How to Upload to Arduino Mega
1.  Ensure you have the **Arduino IDE** installed.
2.  Download the entire `code` folder.
3.  Open the `line_following_robot.ino` file in the Arduino IDE.
    *   **Note:** When you open the `.ino` file, the Arduino IDE will automatically detect the `.h` and `.cpp` files in the same directory and open them as separate tabs.
4.  Connect your Arduino Mega to your computer.
5.  Select **Tools > Board > Arduino Mega or Mega 2560**.
6.  Select the correct **Port**.
7.  Click the **Upload** button (Right Arrow icon).

## Hardware Used
- Arduino Mega
- IR Sensors
- TCS3200 Color Sensor
- Motor Driver
- DC Motors
- Power Supply

## Software Used
- Arduino IDE
- Embedded C/C++

## Author
**Muhammad Ali Mustafa**  
LinkedIn: https://linkedin.com/in/muhammad-ali-mustafa  
GitHub: https://github.com/muhammad-ali-mustafa
