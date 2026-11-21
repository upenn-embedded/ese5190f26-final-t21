# Gesture-Controlled Smart Delivery Robot

**Course:** ESE 5190 – Smart Devices, Fall 2026  
**Project Type:** Three-Wheel Differential-Drive Robot  
**Team:** Milk Frog (Team 21)  
**Members:** Jiahao Ren, Wenbo Qu, Wenhao Lai  
**Repository:** https://github.com/upenn-embedded/ese5190f26-final-t21

> **Project update — November 13, 2026:** The sections marked *Original Proposal* below document our initial plan. During Sprint #1, we began transitioning from the originally proposed Bluetooth interface to **ESP32 Wi-Fi / Blynk remote control** and exploring **camera-based visual following on a Raspberry Pi 5 (8 GB)**. The original block diagram and certain SRS/HRS requirements still show Bluetooth and preliminary obstacle-sensing hardware; these items require an updated design review and confirmation with our Account Manager. See [Sprint #1](#sprint-1--november-13-2026) for current progress.

## Table of Contents

- [1. Abstract](#1-abstract)
- [2. Motivation](#2-motivation)
- [3. System Block Diagram](#3-system-block-diagram)
- [4. Design Sketches](#4-design-sketches)
- [5. Software Requirements Specification (SRS)](#5-software-requirements-specification-srs)
- [6. Hardware Requirements Specification (HRS)](#6-hardware-requirements-specification-hrs)
- [7. Bill of Materials (BOM)](#7-bill-of-materials-bom)
- [8. Final Demo](#8-final-demo)
- [9. Sprint Planning](#9-sprint-planning)
- [Sprint #1 — November 13, 2026](#sprint-1--november-13-2026)

---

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

- A team member began developing a camera-based visual tracking / following subsystem using a **Raspberry Pi 5 (8 GB)**. We have successfully configurate the raspberrypi 5, including the virtual development environment which installs the related python development kits and finished the hardwire configuration such as camera.![alt text](images/raspberrypi_camera_test.png)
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
