
# Sprint #2 — November 20, 2026

## 1. Progress Over the Past Week

During Sprint #2, our team focused on gesture recognition, ultrasonic distance sensing, and AI-based human detection and tracking. We successfully demonstrated the PAJ7620U2 gesture recognition system and the Raspberry Pi 5 human detection and tracking subsystem.

### 1.1 PAJ7620U2 Gesture Recognition

We connected the PAJ7620U2 gesture recognition sensor to the microcontroller through I2C and tested gesture detection.

The sensor successfully recognized six gestures:

- UP (`0x004`)
- DOWN (`0x008`)
- LEFT (`0x002`)
- RIGHT (`0x001`)
- FORWARD (`0x010`)
- BACKWARD (`0x020`)

The detected gestures and corresponding hexadecimal codes were displayed through the Serial Monitor.

**Results:**
- Successfully detected all six gesture types.
- Verified that the microcontroller could receive and display gesture information.
- Gesture-based motor control integration remains pending.

**Proof of Work:**

![PAJ7620U2 Gesture Recognition](images/sprint2_gesture.jpg)

*Figure 9. PAJ7620U2 gesture recognition results displayed through the Serial Monitor.*

### 1.2 Raspberry Pi 5 — AI Human Detection and Tracking

We developed a real-time human detection and tracking subsystem using a Raspberry Pi 5 (8 GB) and a camera.

**Implementation:**

- Configured the camera for real-time video capture at 640 × 480 resolution.
- Implemented human detection using YOLO11 Nano.
- Integrated ByteTrack to assign tracking IDs to detected people.
- Implemented target direction classification: LEFT, CENTER, RIGHT, and NO PERSON.
- Developed a Flask-based web interface for live video streaming.
- Used VS Code port forwarding to view the camera feed on a Mac.

**Testing and Results:**

- Successfully detected people using YOLO11 Nano.
- Displayed bounding boxes and confidence scores.
- Assigned tracking IDs to detected people using ByteTrack.
- Identified the relative target direction.
- Verified the NO PERSON state when no person was detected.
- Displayed real-time detection and tracking results through the Flask interface.

In one recorded test, the system detected a person with tracking ID 1, confidence score 0.94, and direction RIGHT.

The system currently performs visual detection and tracking. Integration with the main microcontroller and autonomous robot movement remains pending.

**Proof of Work:**

![Human Tracking](images/sprint2_tracking.jpg)

*Figure 10. YOLO11 Nano and ByteTrack human tracking showing the target ID, bounding box, confidence score, and direction.*

![No Person Detection](images/sprint2_no_person.jpg)

*Figure 11. Live camera interface displaying the NO PERSON state.*

### 1.3 Ultrasonic Distance Sensor Testing

We connected an ultrasonic distance sensor to the microcontroller using a breadboard and jumper wires.

**Implementation and Testing:**

- Assembled the ultrasonic sensor circuit.
- Connected the sensor to the microcontroller.
- Conducted preliminary distance measurement tests.
- Investigated its application for obstacle detection.

**Results:**

- Completed preliminary ultrasonic distance measurement testing.
- Further quantitative testing is required to verify detection performance at 20 cm.
- Integration with automatic braking and rear obstacle warning remains pending.

**Proof of Work:**

![Ultrasonic Sensor Testing](images/sprint2_ultrasonic.jpg)

*Figure 12. Ultrasonic distance sensor connected on a breadboard for preliminary distance measurement testing.*

### 1.4 SRS and HRS Requirement Validation

#### HRS-05 — Gesture Recognition Sensor

**Requirement:**

The system shall integrate a PAJ7620U2 gesture recognition sensor communicating through I2C.

**Test Procedure:**

1. Connected the PAJ7620U2 gesture sensor to the microcontroller through I2C.
2. Performed different hand gestures in front of the sensor.
3. Observed the corresponding outputs through the Serial Monitor.

**Results:**

- Successfully detected UP, DOWN, LEFT, RIGHT, FORWARD, and BACKWARD gestures.
- Displayed the gesture names and hexadecimal values.
- Demonstrated repeated gesture recognition.

**Status: PASS — Functional Validation**

The sensor successfully communicated gesture information to the microcontroller. A separate I2C logic-analyzer capture was not included in the current evidence.

**Evidence:** Figure 9.

#### SRS-08 — Human Detection and Tracking

**Requirement:**

The robot shall achieve human detection and tracking using a YOLO model.

**Test Procedure:**

1. Started the camera and YOLO11 Nano program on the Raspberry Pi 5.
2. Placed a person in front of the camera.
3. Observed the bounding box, confidence score, and tracking ID.
4. Moved the person within the camera view to test tracking.
5. Removed the person from the camera view to test the NO PERSON state.

**Results:**

- Successfully detected a person using YOLO11 Nano.
- Displayed the person's bounding box and confidence score.
- Assigned a tracking ID using ByteTrack.
- Correctly identified the target direction in the recorded test.
- Displayed NO PERSON when no person was detected.
- Presented the detection results through the Flask live video interface.

**Status: PASS — Functional Validation**

The standalone AI subsystem satisfies the current SRS-08 human detection and tracking requirement. Autonomous motor control based on visual tracking remains future work.

**Evidence:** Figures 10 and 11.

#### HRS-02 — Front Obstacle Detection

**Requirement:**

The front sensing subsystem shall detect obstacles at distances of at least 20 cm in the intended test environment.

**Progress:**

- Connected an ultrasonic distance sensor to the microcontroller.
- Performed preliminary distance measurement testing.

**Status: IN PROGRESS**

Quantitative test results demonstrating detection at 20 cm or greater have not yet been documented.

**Evidence:** Figure 12.

### 1.5 Challenges and Observations

**Raspberry Pi Network Connectivity**

We experienced network connectivity issues when connecting the Raspberry Pi to the apartment Wi-Fi. A mobile hotspot was used as an alternative for SSH access and remote development.

**Tracking ID Consistency**

Tracking IDs may change when a person leaves the camera view and later re-enters. Additional target-selection and recovery logic may be needed.

**System Integration**

Gesture recognition, ultrasonic distance measurement, and AI-based human tracking have been tested independently. Integration with the robot's motor control system remains pending.

**Communication Architecture**

The project is transitioning from the originally proposed Bluetooth interface to ESP32 Wi-Fi/Blynk control. The relevant SRS/HRS requirements and system block diagram still require review and updates.

---

## 2. Overall Status of the Project

During Sprint #2, our team made progress in sensor testing and AI development.

**Completed or Functionally Verified:**

- PAJ7620U2 gesture recognition.
- YOLO11 Nano real-time human detection.
- ByteTrack person tracking with target IDs.
- LEFT/CENTER/RIGHT/NO PERSON classification.
- Flask-based live video streaming.
- Preliminary ultrasonic distance measurement testing.

**Previously Developed:**

- ESP32 Wi-Fi/Blynk remote-command prototype from Sprint #1.

**Remaining Work:**

- Integrate gesture commands with motor control.
- Connect Raspberry Pi AI outputs to the main microcontroller.
- Implement autonomous human-following movement.
- Complete motor control and chassis integration.
- Integrate ultrasonic obstacle detection with automatic braking.
- Test communication-loss safety mechanisms.
- Complete additional quantitative SRS/HRS validation.

The AI subsystem has progressed from initial development to working human detection and tracking. The next major milestone is to integrate these independently tested subsystems into a functional mobile robot.

---

## 3. Plans for Next Week

| Task | Assigned Member | Estimated Time | Definition of Done |
|---|---|---|---|
| Integrate gesture commands with motor control | Wenbo Qu / Jiahao Ren | 3–5 hours | Gesture commands successfully trigger motor control |
| Implement Raspberry Pi-to-MCU communication | Wenhao Lai / Jiahao Ren | 3–5 hours | MCU receives and interprets AI direction commands |
| Develop basic autonomous human following | Wenhao Lai / Jiahao Ren | 4–6 hours | Robot responds to the target's relative position |
| Integrate ultrasonic obstacle detection | Jiahao Ren | 3–4 hours | Robot detects obstacles and performs the intended safety response |
| Complete system integration and validation | All Members | 4–6 hours | Demonstrate integrated functionality and record test evidence |

*Task assignments and time estimates are preliminary and subject to team confirmation.*

### Next Milestone

Our next priority is to integrate the gesture recognition, ultrasonic sensing, Wi-Fi communication, and Raspberry Pi AI subsystems with the main motor controller.

We will focus on reliable robot movement, safety mechanisms, and additional SRS/HRS validation before the final demonstration.
