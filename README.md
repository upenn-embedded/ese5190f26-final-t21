# Milk Frog — Gesture-Controlled Smart Delivery Robot

**ESE 5190 – Smart Devices | Fall 2026 | University of Pennsylvania**  

**Team Number:** T21 **Team Name:** Milk Frog

| Team Member Name | Email Address |
| --- | --- |
| Jiahao Ren | [jiahren@engineering.upenn.edu](mailto:jiahren@engineering.upenn.edu) |
| Wenbo Qu | [qu8@engineering.upenn.edu](mailto:qu8@engineering.upenn.edu) |
| Wenhao Lai | [wenhao03@engineering.upenn.edu](mailto:wenhao03@engineering.upenn.edu) |

**Repository:** https://github.com/upenn-embedded/ese5190f26-final-t21  
**Project website:** [Milk Frog — Final Project](https://upenn-embedded.github.io/ese5190f26-final-t21/)

## Final Project Overview

Milk Frog is a four-wheel smart delivery robot combining smartphone control, wireless hand-gesture control, front obstacle detection, analog pressure sensing and camera-based person following. The ATmega328PB handles embedded sensing and safety arbitration, two ESP32 boards provide wireless command transport, and a Raspberry Pi 5 supports computer vision. Red and blue LEDs provide obstacle and pressure feedback respectively.

The final prototype evolved from the original three-wheel Bluetooth proposal to a four-wheel Wi-Fi/ESP-NOW platform. The report below describes the final implementation; the original proposal and November sprint records are retained afterward as historical documentation, not as the current project status.

## Table of Contents

- [Final Project Report](#final-project-report)
- [Final hardware](#final-hardware)
- [Software and communication architecture](#software-and-communication-architecture)
- [Final demonstration](#final-demonstration)
- [SRS validation](#software-requirements-srs--validation)
- [HRS validation](#hardware-requirements-hrs--validation)
- [Validation evidence](#validation-evidence)
- [Engineering reflections](#engineering-reflections)
- [External libraries and interfaces](#appendix--external-libraries-and-interfaces)
- [Project Development History](#project-development-history)

## Final Project Report

## Final hardware

The completed prototype uses a four-wheel car base with Raspberry Pi 5 hardware, ATmega328PB safety logic, two ESP32 boards, a PAJ7620U2 gesture sensor, front ultrasonic sensing, an analog pressure sensor and indicator LEDs. The phone controls the robot through Blynk Wi-Fi; the remote gesture transmitter sends messages through ESP-NOW. The project originally proposed a three-wheel platform and Bluetooth, but its final implementation differs.

![Final robot — side view](docs/assets/final_angle_side.webp)
![Final robot — front view](docs/assets/final_angle_front.webp)
![Final robot — top view](docs/assets/final_angle_top.webp)

## Software and communication architecture

1. PAJ7620U2 → I2C → ESP32 #1 → ESP-NOW → ESP32 #2.
2. Blynk phone interface → Wi-Fi → ESP32 #2.
3. ESP32 #2 → wired control → ATmega328PB; front ultrasonic and pressure sensors → ATmega328PB.
4. ATmega328PB motion/override logic and Raspberry Pi-based perception interact with the on-board vehicle-control system. The retained documentation does not establish the exact physical motor-interface wiring.

The latest ATmega328PB C source uses a Timer0 1-ms counter, Timer1 and a pin-change interrupt to time ultrasonic echoes, ADC0/PC0 for the analog pressure sensor, a PB7 button for manual/automatic mode selection, red/blue indicator LEDs, and a forward-brake-neutral-reverse state machine. In the code, `DISTANCE_THRESHOLD` is `40.0f` cm and `PRESSURE_THRESHOLD` is `500` ADC counts. These are programmed thresholds, **not measured outcomes**.

## Final demonstration

The 2:41 video demonstrates the team introduction, phone control, hand-gesture control, pressure and ultrasonic sensing, mode switching, and person-following/vision footage. The video has English captions and is hosted within the website `docs/assets/` folder.


Validation is based on retained Sprint/MVP records, final demonstration footage, firmware inspection and a fresh run of the repository’s Python unit tests. Recorded observations are distinguished from configured values. Missing physical measurements are reported as limitations; the original requirement IDs and targets are retained.

## Software requirements (SRS) — validation

| ID | Original target | Result and evidence | Status |
|---|---|---|---|
| SRS-01 | Five movement commands: forward, backward, left, right, stop. | Phone and gesture drive demonstration; 5 command types implemented. Reverse gesture required a repeat; no complete trial count. | Partial |
| SRS-02 | Stop within 300 ms for a front obstacle closer than 20 cm. | Obstacle insertion during forward driving produced a stop. Firmware uses a 40 cm threshold, 60 ms sensing period and 200 ms brake command. Physical stop latency not recorded. | Partial |
| SRS-03 | Rear warning within 300 ms for an obstacle closer than 20 cm. | Rear warning not demonstrated in the final scope. | Not demonstrated |
| SRS-04 | Bluetooth command response within 200 ms. | Blynk Wi-Fi and ESP-NOW replace Bluetooth. Demonstrated remote movement; latency not measured. | Revised design |
| SRS-05 | Stop within 1 s after Bluetooth link loss. | ESP-NOW receiver implements a 1000 ms inactivity timeout; vehicle-level link-loss behavior not tested in retained records. | Code evidence |
| SRS-06 | At least 4 supported gestures with response within 500 ms. | Sprint 2 serial-monitor test recognized 6 gesture types (UP, DOWN, LEFT, RIGHT, FORWARD, BACKWARD); final sender maps 5 gesture types to motion/stop. End-to-end 500 ms target unverified. | Partial |
| SRS-07 | Safety braking takes priority over forward commands. | MVP obstacle test blocked forward commands from 2 control sources: Blynk and gesture remote. Final firmware uses a 40 cm threshold. | Functional pass |
| SRS-08 | YOLO-based human detection and tracking. | Sprint 2 recorded tracking ID 1, confidence 0.94, direction RIGHT; NO PERSON also demonstrated. Re-run of target-selection and GPIO-output unit tests: 9/9 passed (5 + 4). Not a tracking accuracy measurement. | Validated subsystem |

## Hardware requirements (HRS) — validation

| ID | Original target | Result and evidence | Status |
|---|---|---|---|
| HRS-01 | Two independently driven DC motors and one passive caster. | Four-wheel chassis replaced original three-wheel layout; vehicle movement demonstrated. Original drive topology not retained. | Revised design |
| HRS-02 | Front obstacle detection at distances of at least 20 cm. | Front ultrasonic sensor integrated and obstacle stop demonstrated. Firmware threshold 40 cm; calibrated detection range not recorded. | Partial |
| HRS-03 | Rear obstacle detection at distances of at least 20 cm. | No rear sensing validation in retained final records. | Not demonstrated |
| HRS-04 | At least one analog sensor sampled by MCU ADC. | Pressure sensor sampled through ADC0/PC0 (10-bit ADC); threshold 500 counts drives blue LED. Final video shows pressure indication; raw ADC samples not retained. | Functional pass |
| HRS-05 | PAJ7620U2 gesture sensor integrated through I2C. | Sprint 2 connected sensor over I2C and recorded 6 recognized gesture types with serial output; final remote uses configured 100 kHz I2C. | Functional pass |
| HRS-06 | Bluetooth module exchanges movement commands with MCU. | Two ESP32 boards provide Blynk Wi-Fi and ESP-NOW command transport instead of Bluetooth. | Revised design |
| HRS-07 | Independent control of two motors and a buzzer. | Vehicle drive and LEDs demonstrated; independent motor channel and buzzer validation not retained. | Partial |

## Validation evidence

[Final demonstration video](https://upenn-embedded.github.io/ese5190f26-final-t21/#video) · [Python unit-test log](docs/evidence/unit_tests.txt)

### SRS-06 — Gesture recognition

**Method:** Perform supported gestures and observe serial output; demonstrate remote motion.

**Result:** 6 distinct gesture types recognized in Sprint 2; 500 ms response not measured.

![Gesture recognition evidence](docs/evidence/mvp_gesture.webp)

[Original Sprint capture](https://github.com/user-attachments/assets/dfeb86b8-2a17-4d44-b165-284c90897978)

### SRS-07 — Safety arbitration

**Method:** Place an obstacle in front of the robot; request forward motion from each remote input.

**Result:** 2 command sources blocked in documented MVP demonstration; stopping latency not recorded.

![Safety arbitration evidence](docs/evidence/mvp_obstacle.webp)

### SRS-08 — Vision and tracking

**Method:** Move a person into and out of the camera view; re-run pure Python tests.

**Result:** Recorded confidence 0.94 (one detection); 9/9 unit tests passed.

![Vision and tracking evidence](docs/evidence/detected.webp)

[Original Sprint capture](https://github.com/user-attachments/assets/41495874-7b86-41aa-b00f-b3b0270e549a)

### HRS-02 — Front ultrasonic sensing

**Method:** Place an obstacle in front of the installed sensor during forward motion.

**Result:** Functional stop observed; 40 cm configured threshold, not a measured range.

![Front ultrasonic sensing evidence](docs/evidence/four_wheel_robot_ultrasonic.webp)

### HRS-04 — Analog pressure sensing

**Method:** Apply pressure and observe blue LED in final demonstration; inspect ADC path.

**Result:** 1 analog input, 10-bit ADC, 500-count configured threshold; raw readings unavailable.

![Analog pressure sensing evidence](docs/assets/robot_build.webp)

### HRS-05 — I2C gesture peripheral

**Method:** Connect sensor over I2C and observe serial output for distinct gestures.

**Result:** 6 gesture types recognized; bus waveform not captured.

![I2C gesture peripheral evidence](docs/evidence/gesture_remote_closeup.webp)

[Original Sprint capture](https://github.com/user-attachments/assets/dfeb86b8-2a17-4d44-b165-284c90897978)

## Engineering reflections

- **Learned:** Embedded systems become significantly more challenging when Wi-Fi, ESP-NOW, microcontroller state machines, analog sensing and Raspberry Pi computer vision must operate together.
- **Successes:** Integrated two remote command sources and physical safety sensing with a four-wheel prototype. The latest demonstration also shows a mode button and person-tracking screen.
- **Challenges:** Chassis selection, interface integration, exposed wiring and an initially inconsistent backward gesture required iteration and careful observation of real outputs.
- **Changes:** The design moved from a three-wheel Bluetooth plan to a four-wheel Wi-Fi/ESP-NOW platform. The validation tables distinguish the revised design from the original requirements.
- **Next steps:** Quantify stop distance/delay, gesture accuracy, pressure sensor readings and following behavior; improve cable management, power integrity and failure-mode testing.

## Appendix — External libraries and interfaces

- **Blynk / WiFi / WiFiClient:** the phone dashboard sends virtual-pin events through Blynk over Wi-Fi; the receiver callbacks convert these events to command states. The library handles network connection and event dispatch.
- **ESP-NOW / ESP Wi-Fi / FreeRTOS queue:** the sender transmits short command messages to a configured peer over the 2.4 GHz Wi-Fi radio. Receive callbacks enqueue commands for processing outside the callback. The receiver uses an inactivity timeout for gesture commands.
- **Wire / DFRobot_PAJ7620U2:** Wire implements I2C transactions; the sensor library initializes sensor registers and reads gesture flags, which the sender maps to movement commands. The sender configures a 100 kHz bus.
- **Picamera2 / libcamera / OpenCV:** camera frames are acquired through the camera pipeline, processed and encoded for streaming. **Ultralytics YOLO11 Nano / ByteTrack** detect people and associate detections across frames using tracking IDs. The project’s target-selection and direction-output modules convert tracking results into control states. **gpiozero** drives GPIO outputs; **Flask** serves the live camera stream.
- The ATmega328PB application uses register-level C for ADC sampling, timer/interrupt-based ultrasonic sensing, LED feedback and motion arbitration. External library internals were not independently audited; the explanations describe how the project uses them.

---

# Project Development History

The following sections preserve the original proposal and November sprint records. Dates, planned features, and statements about work in progress refer to those historical milestones, not the December 7 final prototype.

## 1. Abstract

This project aims to develop a three-wheel intelligent mobile robot based on a microcontroller-driven embedded system.

The original proposal includes basic movement, front obstacle detection and automatic braking, rear obstacle warning, Bluetooth remote control, and gesture-based interaction. The robot will integrate sensors, motor drivers, wireless communication, and embedded firmware. Smartphone control, an OLED display, and closed-loop motor control are additional possible features.

We are also interested in exploring AI-based human following, object recognition, visual command recognition, and potentially ML-based terrain classification. These extensions depend on our development progress.

**Current development update:** An ESP32 Wi-Fi / Blynk control prototype has undergone preliminary testing, and the team is developing camera-based visual tracking with a Raspberry Pi 5 (8 GB). These changes are documented in Sprint #1 rather than being treated as completed robot functions.

## 2. Motivation

Mobile robots are increasingly used for indoor assistance, transportation, and interactive smart devices. Reliable operation requires the integration of sensing, movement control, communication, and human-machine interaction.

Our goal is to investigate how these technologies can form an interactive embedded robotic platform. The original system concept combines wireless control and hand gestures, with obstacle detection intended to improve safety.

This project covers firmware development, mechanical design, subsystem integration, and performance validation. Optional computer-vision features may allow the robot to perceive its surroundings and respond autonomously.

## 3. System Block Diagram

The original proposed architecture consists of a microcontroller-based core system and optional AI / ML modules. The core system covers movement, obstacle detection, wireless control, and gesture recognition.

### 3.1 Core Embedded System

**1. Microcontroller (MCU)**

- Execute the main robot-control logic.
- Process sensor readings and user commands.
- Generate PWM signals for motor control.
- Manage operating modes and safety mechanisms.
- Interface with peripherals through UART, I2C, ADC, and GPIO.

**2. Motor Control System**

- Two independent DC motors controlled by a dual-channel H-bridge.
- Differential-drive movement for forward, backward, and turning motions.
- Optional rotary encoders for wheel-speed feedback and closed-loop control.

**3. Obstacle Detection System — Original Proposal**

- Front distance sensing for automatic braking.
- Rear distance sensing for obstacle warning.
- At least one analog sensor sampled through the MCU ADC.

**4. Gesture Recognition System**

- PAJ7620U2 gesture recognition sensor.
- I2C interface with the MCU.
- Conversion of supported gestures into movement commands.

**5. Wireless Communication — Original Proposal**

- Originally proposed: Bluetooth module communicating with the MCU via UART.
- Current development direction: ESP32 Wi-Fi communication with smartphone control. Final interface details are still subject to subsystem integration.

**6. Output and Feedback System — Original Proposal**

- Buzzer for obstacle warning.
- Optional OLED display for robot status and operating modes.
- Optional speaker and microphone for audio interaction.

**7. Power Management**

- Course-approved battery or protected power source.
- Appropriate regulation and power distribution to the control and motor subsystems.

### 3.2 Preliminary System Block Diagram

![Original proposal: preliminary core embedded system block diagram](images/proposal_core_block_diagram.png)

*Figure 1. Original proposal block diagram. The Bluetooth path, distance sensors, and buzzer shown here are preliminary and do not yet reflect the revised Wi-Fi / Raspberry Pi development plan.*

### 3.3 Optional AI / ML Expansion (May Have)

**Priority 1 — AI Human Following**

- Detect a person using a camera and an ML-based model.
- Estimate the relative target position and issue movement commands.
- Aim to follow a person while maintaining a safe distance.

**Priority 2 — Object Recognition and Visual Commands**

- Recognize objects or visual commands using camera input.
- Explore responses to signs or directional arrows.
- Optionally implement basic object-search behavior.

**Priority 3 — ML-Based Terrain Classification**

- Collect motion data from an IMU, wheel encoders, or motor measurements.
- Explore classification of surfaces such as carpet, wood, and tile.
- Potentially adjust motor speed or control parameters based on classification.

Other proposed extensions include voice-command recognition and recognition of slipping or blocked movement. Core robot safety functions must not depend on optional AI inference.

### 3.4 Optional AI / ML Architecture

![Original proposal: AI and ML subsystem architecture](images/proposal_ai_ml_architecture.png)

*Figure 2. Original conceptual processing pipeline for optional AI / ML features. Raspberry Pi 5 (8 GB) visual tracking work began during Sprint #1.*

## 4. Design Sketches

The proposed vehicle uses two independently driven wheels and one passive caster wheel.

The original mechanical layout includes front and rear sensors, a top-mounted gesture sensor, a central controller and motor driver, a lower battery compartment, and space for optional display or AI hardware. Mechanical parts may be assembled with an existing chassis, brackets, or 3D-printed components.

### 4.1 Top View

![Original proposal: top-view mechanical sketch](images/proposal_top_view.png)

*Figure 3. Original top-view sketch. Layout is provisional and will be revised to reflect actual purchased and available parts.*

### 4.2 Side View

![Original proposal: side-view mechanical sketch](images/proposal_side_view.png)

*Figure 4. Original side-view sketch. The final chassis layout and component mounting will be confirmed during integration.*

## 5. Software Requirements Specification (SRS)

The following requirements are reproduced from the **original proposal**. Numerical targets were preliminary and should be confirmed against the final hardware. Bluetooth-specific requirements require revision if the project formally adopts Wi-Fi.

| ID | Software Requirement |
| --- | --- |
| SRS-01 | The robot shall execute five basic movement commands: forward, backward, left, right, and stop. |
| SRS-02 | The robot shall stop forward movement within 300 ms of detecting a front obstacle closer than 20 cm. |
| SRS-03 | The robot shall activate a warning output within 300 ms of detecting a rear obstacle closer than 20 cm. |
| SRS-04 | The robot shall respond to valid Bluetooth movement commands within 200 ms under normal operating conditions. |
| SRS-05 | The robot shall stop automatically within 1 second after Bluetooth communication is lost during remote-control operation. |
| SRS-06 | The robot shall recognize and respond to at least four supported PAJ7620U2 gesture commands within 500 ms under specified test conditions. |
| SRS-07 | The robot shall prioritize safety braking over forward movement commands when an obstacle is detected within the specified safety distance. |
| SRS-08 | The robot shall achieve the human detection and tracking using Yolo model. |

### Software Validation Plan

Testing will include measuring command response times, recording behavior around obstacles, checking behavior after loss of the wireless controller, and repeating gesture trials. Evidence will include data tables, images, videos, and debugging logs. If AI / ML features are implemented, we will evaluate them separately using suitable measures such as tracking performance, recognition accuracy, and inference latency.

**Change requiring review:** SRS-04 and SRS-05 explicitly refer to Bluetooth. Our Sprint #1 Blynk test is a Wi-Fi communication prototype, **not yet a quantitative verification of either original requirement** and not yet a demonstration of physical robot movement under SRS-01.

## 6. Hardware Requirements Specification (HRS)

The following requirements are from the **original proposal** and remain subject to hardware selection and review.

| ID | Hardware Requirement |
| --- | --- |
| HRS-01 | The robot shall use two independently driven DC motors and one passive caster wheel for differential-drive movement. |
| HRS-02 | The front sensing subsystem shall detect obstacles at distances of at least 20 cm in the intended test environment. |
| HRS-03 | The rear sensing subsystem shall detect obstacles at distances of at least 20 cm in the intended test environment. |
| HRS-04 | The system shall include at least one analog sensor whose output is sampled using the microcontroller's ADC peripheral. |
| HRS-05 | The system shall integrate a PAJ7620U2 gesture recognition sensor communicating through I2C. |
| HRS-06 | The system shall integrate a Bluetooth communication module capable of exchanging movement commands with the microcontroller. |
| HRS-07 | The system shall provide independent control of two DC motors and a buzzer through the microcontroller. |

### Hardware Validation Plan

Hardware tests will include motor actuation, front/rear sensor range, ADC readings from known analog inputs, I2C gesture-sensor communication, wireless/UART communication, and output activation. A multimeter, logic analyzer, oscilloscope, and serial monitor may be used as appropriate.

**Change requiring review:** HRS-06 refers to Bluetooth and must be updated or explicitly approved as a changed requirement if the team uses ESP32 Wi-Fi. Obstacle sensing and buzzer scope must also be reconciled with the current hardware plan.

### Optional AI / ML Hardware

Possible additions include a camera, embedded computing platform, IMU, or wheel encoders. During Sprint #1, the team began investigating camera-based visual following using a Raspberry Pi 5 (8 GB).

## 7. Bill of Materials (BOM)

The original proposal BOM is included below for historical reference. The linked Google Sheet should be treated as the editable source of truth once updated with current component choices.

![Original proposal: hardware bill of materials](images/proposal_original_bom.png)

*Figure 5. Original proposal BOM (historical; prices and planned parts may have changed).* 

![Original proposal: optional AI and ML components](images/proposal_optional_ai_bom.png)

*Figure 6. Original optional AI / ML component list.*

**BOM Google Sheet:** [Team 21 BOM](https://docs.google.com/spreadsheets/d/1pAzOatmpXo6gKcqcuDmo8X6BVhPnX_T180V-fvnvbmg/edit?usp=drive_link)

Current hardware selection and delivery status will be maintained in the BOM and documented in weekly sprints. The Raspberry Pi 5 (8 GB) mentioned in Sprint #1 differs from the originally proposed optional computing platform and should be reflected in the updated BOM if selected.

## 8. Final Demo

The originally proposed demonstration will take place in a controlled indoor environment.

### Core Demonstrations — Original Proposal

1. **Basic movement:** Forward, backward, left, right, and stop.
2. **Wireless remote control:** Receive movement commands and stop when communication is lost.
3. **Front obstacle detection:** Automatically brake near an obstacle.
4. **Rear obstacle warning:** Activate a warning near a rear obstacle.
5. **Gesture control:** Interpret PAJ7620U2 gestures and trigger corresponding commands.

### Optional Demonstrations

- Smartphone control and status feedback.
- Closed-loop motor speed control.
- AI-based human following, object recognition, or visual command recognition.
- ML-based terrain classification, if implemented.

Final demonstrations and acceptance criteria will be adjusted with the Account Manager if components or scope change.

## 9. Sprint Planning

Development is divided into hardware preparation, subsystem implementation, integration, testing, and refinement. Optional AI / ML studies can proceed in parallel without delaying core functions.

### Phase 1 — Hardware Selection and Initial Development

**Original target:** Before November 6, 2026.

- Select critical MCU, motors, and sensors.
- Check availability and ordering status.
- Plan the chassis, basic GPIO/PWM/UART/I2C/ADC tests, and power distribution.
- Evaluate AI hardware and camera feasibility.

### Phase 2 — Core Mobility and Sensing

**Original target:** Sprint #1, November 13, 2026.

- Original planned work: basic motor movement, obstacle sensing, automatic braking, rear warning, and initial SRS/HRS validation.
- **Actual Sprint #1 progress:** Wi-Fi remote-command prototype tested; Raspberry Pi visual-tracking work started; hardware integration delayed by component delivery. See the sprint section below.

### Phase 3 — Communication and Interaction

**Original target:** Sprint #2 / MVP, November 20, 2026.

- Integrate wireless control and hand-gesture input.
- Connect user commands to motor control.
- Test communication-loss handling.
- Demonstrate core electronics and firmware functionality.
- Continue selected AI / ML experiments if feasible.

### Phase 4 — Integration and Refinement

**Target:** Before Final Demo.

- Improve subsystem reliability and finish chassis assembly.
- Perform repeated system tests and verify the agreed SRS/HRS.
- Implement optional features only after core functionality is reliable.

### Preliminary Team Responsibilities

| Workstream | Responsibilities from Original Proposal | Member |
| --- | --- | --- |
| Hardware, Mechanical & AI / ML | Chassis, motor driver, power distribution, wiring, AI hardware feasibility and model development | Wenhao Lai |
| Embedded Firmware & Control | PWM, motor control, obstacle detection, safety logic | Jiahao Ren |
| Communication & Integration | Wireless communication, PAJ7620U2, communication protocols, testing and integration | Wenbo Qu |

These are the preliminary responsibilities from the proposal; assignments for each sprint should be confirmed by the team. All members contribute to integration, testing, documentation, and the final demonstration.

---

## Sprint #1 — November 13, 2026

### 1. Progress Over the Past Week

#### 1.1 Component Selection and Hardware Preparation

- Continued hardware selection and purchasing preparations for the smart delivery robot.
- Checked available Detkin Lab components and identified possible parts for power distribution and analog sensing.
- Some key components, including the gesture sensors, had not arrived at the time of this sprint review.
- As a result, full chassis electronics integration and gesture-sensor testing are pending.

#### 1.2 ESP32 Wi-Fi Remote-Control Prototype

- Adapted a previously used Lab 4 ESP32 / Blynk setup to implement four directional control inputs: **UP, DOWN, LEFT, RIGHT**.
- Implemented software handlers for Blynk virtual pins **V1–V4** and a **STOP** output when the final pressed direction button is released.
- Ran preliminary mobile-to-ESP32 Wi-Fi control tests. The serial output screenshot shows **UP, DOWN, LEFT, and STOP** messages. A corresponding RIGHT message is not visible in the currently saved evidence.
- The ESP32 program is committed to the team GitHub repository. This prototype currently prints command status and does **not** establish physical motor operation.

**Blynk mobile interface:**

<img src="images/sprint1_blynk_mobile.png" alt="Blynk mobile dashboard with Up, Down, Left, Right buttons" width="260">

*Figure 7. Blynk mobile dashboard configured with four directional buttons.*

**Serial output evidence:**

<img src="images/sprint1_serial_monitor.png" alt="ESP32 serial output showing UP, STOP, DOWN, and LEFT" width="480">

*Figure 8. Serial output recorded during preliminary Wi-Fi command testing.*

#### 1.3 Raspberry Pi 5 Visual-Tracking Development

- A team member began developing a camera-based visual tracking / following subsystem using a **Raspberry Pi 5 (8 GB)**. We have successfully configurate the raspberrypi 5, including the virtual development environment which installs the related python development kits and finished the hardwire configuration such as camera.
we also ran a pretrained model to test if raspberrypi can work normally.
![alt text](images/detected.png)
- The work is currently in development. No completed tracking accuracy, latency, or person-following performance results are claimed at this stage.
- Integration with the main motor-control system remains pending.
- We also try to train the model on two Raspberry Pi to ensure the accuracy of the model is high enough, which ensures the success of this project.
- We first utilize the established training model, which is implemented on the Raspberry Pi 5. After this model is achived, we will collect pictures and data to train our own model. 

#### 1.4 Proof of Work and Requirement Validation

| Evidence / Test | Observation | Status |
| --- | --- | --- |
| Blynk control interface | Four direction buttons are visible in the mobile dashboard screenshot | Documented |
| ESP32 serial command output | UP, DOWN, LEFT, and STOP appear in the available serial screenshot | Preliminary test documented |
| Wi-Fi command firmware | Four Blynk callback mappings and a STOP-handling routine were implemented and committed | Development work completed; end-to-end physical actuation not tested |
| Raspberry Pi visual following | Camera-based subsystem development is in progress | In progress; performance not yet validated |
| **Formal SRS validation** | Wi-Fi command reception has preliminary evidence, but the original SRS targets are not yet quantitatively verified | **Pending** |
| **Formal HRS validation** | No completed hardware measurement satisfying an original HRS has been provided for this sprint | **Pending** |

The course requires at least **one verified HRS and one verified SRS per sprint**, supported by tests and measurements. These results have not been supplied yet; the team should complete or document them with the Account Manager rather than claiming an unperformed PASS.

### 2. Overall Status of the Project

The project is in an early **subsystem development and integration preparation** stage.

- **Working in preliminary tests:** ESP32 Wi-Fi / Blynk command reception and direction logging.
- **In progress:** Raspberry Pi 5 camera-based visual tracking.
- **Pending:** Gesture sensor testing, motor-control integration, final power wiring, and full robot assembly.
- **Main blocker:** Several critical components have not arrived, limiting physical integration and HRS measurements.
- **Architecture change under review:** The original proposal references Bluetooth, while current development uses ESP32 Wi-Fi. The potential role of Raspberry Pi 5 (8 GB) is also being evaluated.

Any changes to the obstacle-detection, buzzer, wireless-control, or AI feature scope should be reviewed with the Account Manager and recorded in the updated requirements and block diagram.

### 3. Plans for Next Week

| Task | Owner (provisional) | Estimated Time | Definition of Done |
| --- | --- | --- | --- |
| Test PAJ7620U2 gesture input when sensors arrive | Wenbo Qu | 3–4 hours | MCU reads and identifies gesture values via I2C; results recorded |
| Continue Raspberry Pi camera tracking | Wenhao Lai | 4–6 hours | Demonstrate target tracking in a camera feed and document observed performance |
| Connect Wi-Fi commands with ATmega motor-control logic | Wenbo Qu / Jiahao Ren | 3–5 hours | Demonstrate that MCU receives commands and drives the motor controller in a controlled test |
| Assemble and verify the power and drive hardware | Jiahao Ren / Wenhao Lai | 3–4 hours | Verify power rails and basic individual motor operation; record measurements |
| Prepare for the MVP Demo | All members | 3–5 hours | Present integrated progress, supporting test evidence, current issues, and next steps |

The owner assignments and hour estimates above are **proposed planning values**, based on the original team responsibilities, and should be confirmed at the sprint meeting.

### Next Milestone — MVP Demo (November 20, 2026)

Priorities are basic controlled movement, the Wi-Fi communication path, initial gesture-sensor verification if parts arrive, and a clear demonstration of progress on camera-based tracking. The team will document remaining integration risks and any revised requirements.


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


[Original MVP demonstration report](MVP_Demo.md)


---
