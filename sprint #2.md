
# Sprint #2 — November 20, 2026

## 1. Progress Over the Past Week

During Sprint #2, our team focused on developing and testing the gesture recognition system, ultrasonic distance sensing, and AI-based human detection and tracking. We successfully completed preliminary testing of these subsystems, while full robot integration remains pending due to the delayed arrival of the chassis.

### 1.1 PAJ7620U2 Gesture Recognition and Control

We connected the PAJ7620U2 gesture recognition sensor to the microcontroller through I2C and implemented firmware for gesture recognition and command processing.

**Implementation:**

- Connected the PAJ7620U2 sensor to the microcontroller through I2C.
- Implemented firmware to recognize and process gesture commands.
- Supported six gestures: UP, DOWN, LEFT, RIGHT, FORWARD, and BACKWARD.
- Displayed detected gestures and corresponding hexadecimal codes through the Serial Monitor.
- Completed preliminary testing of the gesture command-processing code.

**Testing and Results:**

- Successfully recognized all six gesture types.
- Verified that the gesture recognition and command-processing code worked during preliminary tests.
- Confirmed that the corresponding gesture information could be displayed through serial output.
- Full gesture-controlled robot movement could not be tested because the chassis was not yet available.

**Proof of Work:**

![Gesture Recognition](https://github.com/user-attachments/assets/dfeb86b8-2a17-4d44-b165-284c90897978)

*Figure 9. PAJ7620U2 gesture recognition results displayed through the Serial Monitor.*

### 1.2 Raspberry Pi 5 — AI Human Detection and Tracking

We developed and tested a real-time human detection and tracking subsystem using a Raspberry Pi 5 (8 GB) and a camera.

**Hardware Setup:**

- Connected the Raspberry Pi camera to the Raspberry Pi 5 using a camera ribbon cable.
- Powered and configured the Raspberry Pi 5 for camera-based AI development.
- Successfully initialized the camera for real-time video capture.

**Implementation:**

- Configured the Raspberry Pi camera for real-time video capture at 640 × 480 resolution.
- Implemented human detection using the pretrained YOLO11 Nano model.
- Integrated ByteTrack to assign tracking IDs to detected people.
- Implemented target direction classification: LEFT, CENTER, RIGHT, and NO PERSON.
- Developed a Flask-based web interface for real-time video streaming.
- Used VS Code port forwarding to access the live camera feed from a Mac.

**Testing and Results:**

- Successfully detected people using YOLO11 Nano.
- Displayed bounding boxes and confidence scores.
- Assigned tracking IDs to detected people using ByteTrack.
- Identified target direction based on the detected person's position.
- Verified the NO PERSON state when no person was detected.
- Successfully displayed the detection and tracking results through the Flask live video interface.

In one recorded test, the system detected a person with tracking ID 1, a confidence score of 0.94, and direction RIGHT.

The AI subsystem currently performs visual detection and tracking. Communication with the main microcontroller and autonomous robot movement remain future integration tasks.

**Proof of Work:**

<img width="4284" height="5712" alt="IMG_6069 2" src="https://github.com/user-attachments/assets/f1eefd8c-1778-4f84-ab8a-1a35fdd853a6" />


*Figure 10. Raspberry Pi 5 connected to the camera through a ribbon cable for AI-based human detection and tracking.*

![Human Tracking](https://github.com/user-attachments/assets/41495874-7b86-41aa-b00f-b3b0270e549a)

*Figure 11. YOLO11 Nano and ByteTrack human tracking displaying the target ID, bounding box, confidence score, and direction.*

![No Person Detection](https://github.com/user-attachments/assets/ed081716-917c-40eb-a253-b68f8ab548aa)

*Figure 12. Live camera interface showing the NO PERSON state.*

### 1.3 Ultrasonic Distance Sensor Testing

We connected an ultrasonic distance sensor to the microcontroller using a breadboard and jumper wires.

**Implementation and Testing:**

- Assembled the ultrasonic sensor circuit on a breadboard.
- Connected the ultrasonic sensor to the microcontroller.
- Conducted preliminary ultrasonic distance measurement tests.
- Investigated its application for obstacle detection.

**Results:**

- Completed the preliminary ultrasonic distance measurement test.
- Documented the hardware testing setup.
- Further quantitative testing is required to verify obstacle detection at the specified 20 cm distance.
- Integration with automatic braking and rear obstacle warning remains pending.

**Proof of Work:**

![Ultrasonic Distance Sensor](https://github.com/user-attachments/assets/e4bc9163-0db9-4c9f-b940-73f0c21419db)

*Figure 13. Ultrasonic distance sensor connected on a breadboard for preliminary distance measurement testing.*

### 1.4 SRS and HRS Requirement Validation

#### HRS-05 — Gesture Recognition Sensor

**Requirement:**

The system shall integrate a PAJ7620U2 gesture recognition sensor communicating through I2C.

**Test Procedure:**

1. Connected the PAJ7620U2 gesture sensor to the microcontroller through I2C.
2. Performed different hand gestures in front of the sensor.
3. Observed the detected gesture values through the Serial Monitor.

**Results:**

- Successfully detected UP, DOWN, LEFT, RIGHT, FORWARD, and BACKWARD gestures.
- Displayed the corresponding gesture names and hexadecimal codes.
- Verified repeated gesture detection during testing.

**Status: PASS — Functional Validation**

The gesture sensor successfully provided gesture information to the microcontroller through the implemented I2C interface. A separate I2C logic-analyzer capture was not included in the current evidence.

**Evidence:** Figure 9.

#### SRS-06 — Gesture Command Recognition and Response

**Requirement:**

The robot shall recognize and respond to at least four supported PAJ7620U2 gesture commands within 500 ms under specified test conditions.

**Implementation:**

- Completed the firmware for gesture recognition and command processing.
- Successfully tested the gesture recognition and command-processing code.
- Supported six gesture commands: UP, DOWN, LEFT, RIGHT, FORWARD, and BACKWARD.
- Verified gesture recognition and corresponding command outputs through the Serial Monitor.

**Results:**

- The gesture recognition and command-processing code worked successfully during preliminary testing.
- Six gesture commands were successfully recognized.
- Full integration with the robot's motor-control system could not be tested because the chassis was not yet available.
- The 500 ms response-time requirement has not yet been quantitatively verified.

**Status: PARTIALLY VERIFIED — Code Implementation Completed**

The software implementation and preliminary functional testing were successful. Full robot movement testing and response-time validation remain pending until chassis assembly and motor integration.

**Evidence:** Figure 9.

#### SRS-08 — Human Detection and Tracking

**Requirement:**

The robot shall achieve human detection and tracking using a YOLO model.

**Test Procedure:**

1. Started the camera and YOLO11 Nano detection program on the Raspberry Pi 5.
2. Placed a person in front of the camera.
3. Observed the bounding box, confidence score, tracking ID, and target direction.
4. Moved the person within the camera view to test tracking.
5. Removed the person from the camera view to test the NO PERSON state.

**Results:**

- Successfully detected a person using YOLO11 Nano.
- Displayed the person's bounding box and confidence score.
- ByteTrack assigned a tracking ID to the detected person.
- Correctly classified the target direction in the recorded test.
- Displayed NO PERSON when no person was detected.
- Presented detection and tracking results through the Flask live video interface.

**Status: PASS — Functional Validation**

The standalone AI subsystem satisfies the current SRS-08 human detection and tracking requirement. Autonomous robot movement based on visual tracking has not yet been implemented.

**Evidence:** Figures 10, 11, and 12.

#### HRS-02 — Front Obstacle Detection

**Requirement:**

The front sensing subsystem shall detect obstacles at distances of at least 20 cm in the intended test environment.

**Progress:**

- Connected an ultrasonic distance sensor to the microcontroller.
- Performed preliminary distance measurement testing.
- Documented the hardware test setup.

**Status: IN PROGRESS**

Quantitative test results demonstrating detection at 20 cm or greater have not yet been documented. Integration with the robot's front obstacle-detection system is still pending.

**Evidence:** Figure 13.

### 1.5 Challenges and Observations

**Chassis Delivery Delay**

The chassis was not yet available during Sprint #2. Although gesture command-processing code and individual sensor tests were completed, full motor integration and robot movement testing could not be performed.

**Raspberry Pi Network Connectivity**

We experienced network connectivity issues when connecting the Raspberry Pi to the apartment Wi-Fi. A mobile hotspot was used as an alternative for SSH access and remote development.

**Tracking ID Consistency**

Tracking IDs may change when a person leaves the camera view and later re-enters. Additional target-selection and recovery logic may be needed for autonomous following.

**System Integration**

Gesture recognition, ultrasonic distance measurement, and AI-based human tracking have been tested independently. Further integration is required to connect them with the robot's main motor-control system.

**Communication Architecture**

The project is transitioning from the originally proposed Bluetooth interface to ESP32 Wi-Fi/Blynk communication. The corresponding SRS/HRS requirements and system block diagram still require review and updates.

---

## 2. Overall Status of the Project

During Sprint #2, our team made progress in gesture recognition, ultrasonic sensing, and AI-based human detection and tracking.

**Completed or Functionally Verified:**

- PAJ7620U2 gesture recognition through I2C.
- Gesture command-processing firmware implementation and preliminary testing.
- Recognition of six supported gesture commands.
- Raspberry Pi 5 camera setup and configuration.
- YOLO11 Nano real-time human detection.
- ByteTrack person tracking with target IDs.
- LEFT/CENTER/RIGHT/NO PERSON classification.
- Flask-based live video streaming.
- Preliminary ultrasonic distance measurement testing.

**Previously Developed:**

- ESP32 Wi-Fi/Blynk remote-command reception prototype from Sprint #1.

**Requirement Validation Summary:**

| Requirement | Status | Evidence |
|---|---|---|
| HRS-05 — Gesture Recognition Sensor | PASS — Functional Validation | Figure 9 |
| SRS-06 — Gesture Command Recognition and Response | PARTIALLY VERIFIED | Figure 9 |
| SRS-08 — Human Detection and Tracking | PASS — Functional Validation | Figures 10–12 |
| HRS-02 — Front Obstacle Detection | IN PROGRESS | Figure 13 |

**Remaining Work:**

- Complete chassis assembly and motor integration.
- Connect gesture commands to actual robot movement.
- Verify gesture-command response time within 500 ms.
- Connect Raspberry Pi AI outputs to the main microcontroller.
- Implement autonomous human-following movement.
- Integrate ultrasonic obstacle detection with automatic braking.
- Test communication-loss safety mechanisms.
- Complete additional quantitative SRS/HRS validation.

The gesture-control firmware and AI detection/tracking subsystem have been successfully developed and tested independently. However, full robot integration remains incomplete because the chassis has not yet arrived.

The next major step is to integrate these subsystems into a functional mobile robot.

---

## 3. Plans for Next Week

| Task | Assigned Member | Estimated Time | Definition of Done |
|---|---|---|---|
| Complete chassis assembly and motor integration | Jiahao Ren / Wenhao Lai | 3–5 hours | Robot chassis assembled and basic motor movement verified |
| Integrate gesture commands with motor control | Wenbo Qu / Jiahao Ren | 3–5 hours | Recognized gestures trigger corresponding robot movements |
| Validate SRS-06 response time | Wenbo Qu / Jiahao Ren | 2–3 hours | Verify response to at least four gestures within 500 ms |
| Implement Raspberry Pi-to-MCU communication | Wenhao Lai / Jiahao Ren | 3–5 hours | MCU receives and interprets AI direction commands |
| Develop basic autonomous human following | Wenhao Lai / Jiahao Ren | 4–6 hours | Robot responds to the detected target's relative position |
| Integrate ultrasonic obstacle detection | Jiahao Ren | 3–4 hours | Robot detects nearby obstacles and performs the intended safety response |
| Complete system integration and validation | All Members | 4–6 hours | Demonstrate integrated functionality and record test evidence |

*Task assignments and estimated times are preliminary and subject to team confirmation.*

### Next Milestone

Our next priority is to assemble the chassis and integrate the independently tested subsystems into a functional mobile robot.

We will focus on connecting the gesture recognition, ultrasonic sensing, Wi-Fi communication, and Raspberry Pi AI system with the main motor controller.

We will also complete additional SRS/HRS validation tests and document measured performance, integration challenges, and remaining risks before the final demonstration.
