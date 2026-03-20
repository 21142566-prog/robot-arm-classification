# ROBOT_ARM_CLASSIFICATION
Automatic product classification system using robot arm, loadcell, and computer vision on Raspberry Pi

Overview:

The system automatically brings the product to the weight measuring area, then the product will be captured by the Pi camera and classified by color via OpenCV. The
robot arm will classify them by color and weight to put them into the appropriate containers, displaying full product information and quantity on the screen.

The system integrates:

Embedded control (Arduino)
Computer vision (Raspberry Pi)
Mechanical design (3D parts)
Sensors and actuators
System Architecture
The system consists of the following main components:

Hardware:

Arduino Mega (main controller)
Raspberry Pi (image processing)
Stepper motors (robot arm - XYZ axes)
Servo motors (gripper and sorting mechanism)
Loadcell + HX711 (weight measurement)
Conveyor belt (DC motor)
Limit switches (homing)
Camera module (color detection)

Software:

Arduino C/C++ (control system)
Python (image processing on Raspberry Pi)
Serial communication (Arduino ↔ Raspberry Pi)

Working Principle:

Product moves on the conveyor
Camera captures image → Raspberry Pi processes color
Loadcell measures product weight
Data is sent to Arduino
Robot arm picks the product
Product is placed in the correct position based on: Color & Weight

Project Structure:
.
├── Design 3d files/        # Mechanical design (SolidWorks, STL)
├── Drawing files/          # System diagrams and wiring
├── Program files/
│   ├── CODE_arduino/       # Arduino control code
│   └── CODE_Raspberry/     # Python image processing
├── Video/                  # Demo video link
└── README.md

How to Run:
Arduino
Open project in PlatformIO or Arduino IDE
Upload code to Arduino Mega
Connect sensors and motors correctly

Raspberry Pi
Install required libraries:
pip install opencv-python numpy
Run Python script:
python xla.py

System Diagram:
See images in Drawing files/ket_noi/ for full system wiring and block diagrams.

Demo:
See demo video link in:
Video/link_video.pdf

Features:
Automatic product sorting
Color detection using computer vision
Weight classification using loadcell
Multi-axis robotic arm control
Real-time operation

Technologies Used:
Arduino (Embedded C/C++)
Raspberry Pi (Python, OpenCV)
PlatformIO
Serial Communication
SolidWorks (3D Design)

Future Improvements:
Improve image recognition accuracy
Add web-based monitoring system
Integrate AI/Deep Learning
Optimize robot speed and precision

Author:

                                                                                                                  Name: Nguyen Trong Nhan
                                                                                                                  Project: Robot Arm Product Classification System
