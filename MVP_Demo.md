# MVP Demo — Team 21

## 1. Progress and Implemented Features

For the MVP demo, we assembled the robot chassis and integrated the mobile control, gesture recognition, and front obstacle detection subsystems. Unlike the individual subsystem tests in Sprint #1 and Sprint #2, the robot can now physically move and respond to remote commands.

### 1.1 ESP32 / Blynk Wi-Fi Remote Control

- Integrated the ESP32 and Blynk mobile interface with the robot's motor-control system.
- Successfully controlled the robot's forward movement, left turns, and right turns using a smartphone.
- Verified that the robot responds to commands sent through Wi-Fi.

<img src="images/mvp_robot.png" alt="Assembled robot with onboard electronics" width="450">

*Figure 1. Integrated robot prototype with onboard control electronics and front ultrasonic sensor.*

### 1.2 PAJ7620U2 Wireless Gesture Control

- Connected the PAJ7620U2 gesture recognition sensor to the ESP32 through I2C.
- Implemented wireless communication between the gesture controller and the robot.
- Successfully controlled forward movement, left turns, and right turns using hand gestures.
- Verified physical robot movement in response to remote gesture commands.

<img src="images/mvp_gesture.png" alt="PAJ7620U2 gesture sensor and wireless controller" width="450">

*Figure 2. Remote gesture-control hardware.*

### 1.3 Front Obstacle Detection and Safety Override

- Installed an ultrasonic distance sensor at the front of the robot.
- Implemented automatic stopping when an obstacle is detected within the configured safety distance.
- The obstacle detection logic has priority over forward commands from both the Blynk mobile interface and the gesture controller.
- Verified that the robot stops moving forward when an obstacle is detected and does not move forward again in response to either control method while the obstacle remains within the safety range.

<img src="images/mvp_obstacle.png" alt="Robot and obstacle used for demonstration" width="450">

*Figure 3. Robot and obstacle used for the front obstacle-detection demonstration.*

## 2. MVP Functional Validation

| Feature | Test / Expected Behavior | Status |
| --- | --- | --- |
| Wi-Fi remote control | Move forward and turn left/right using Blynk | PASS |
| Wireless gesture control | Move forward and turn left/right using hand gestures | PASS |
| Front obstacle detection | Detect an obstacle within the configured safety range | PASS |
| Automatic stopping | Stop forward movement when an obstacle is detected | PASS |
| Mobile control safety override | Block forward commands from Blynk while an obstacle is present within the safety range | PASS |
| Gesture control safety override | Block forward gesture commands under the same condition | PASS |

The results above are based on our functional MVP testing. Exact detection distance and command response time have not yet been quantitatively documented.

## 3. Overall Status of the Project

The core MVP functions have been implemented and integrated into the physical robot. The robot supports two wireless control methods and a shared obstacle-detection safety mechanism. Compared with Sprint #1 and Sprint #2, we have progressed from standalone subsystem testing to integrated robot operation.

## 4. Next Steps

- Measure command response time and verify the obstacle detection distance against the project requirements.
- Improve wiring organization and hardware mounting.
- Continue testing the reliability of wireless control and obstacle detection.
- Continue integration of additional project features, including AI-based human tracking.
