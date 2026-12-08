# ESE 5190 — Final Project MVP Demo

**Team 21 — Milk Frog**  
**Members:** Jiahao Ren, Wenbo Qu, Wenhao Lai  
**Project:** Gesture-Controlled Smart Delivery Robot (**four-wheel laboratory vehicle**)  
**Source:** Updated Team 21 four-wheel MVP demo PDF, the original proposal, Sprint #1, Sprint #2, repository firmware, and reported integrated demonstration.

> **MVP hardware update:** The originally proposed three-wheel chassis has been replaced by a **four-wheel laboratory vehicle**. This version describes the actual four-wheel MVP. The phone control uses **Blynk over Wi-Fi, not Bluetooth**. Original requirement IDs remain unchanged to make comparisons with the initial proposal possible.

## Q1. System Block Diagram and Hardware Implementation (9 pts)

The integrated MVP consists of two ESP32 boards, an ATmega328PB, a Raspberry Pi 5 mounted on the vehicle, a PAJ7620U2 gesture sensor, a front ultrasonic distance sensor, and the four-wheel vehicle drive system. The Raspberry Pi and the vehicle are physically integrated.

![Updated four-wheel MVP system block diagram](images/system_block_diagram.png)

*Figure 1. Updated MVP system architecture from the four-wheel PDF (logical signal and power connections).*

### Hardware connections

- **Gesture sensor → ESP32 #1:** The off-board PAJ7620U2 connects through **I2C**. ESP32 #1 recognizes gestures and prepares movement commands.
- **ESP32 #1 → ESP32 #2:** Gesture commands are transmitted wirelessly using **ESP-NOW**, as shown in the sender and receiver source files.
- **Phone → ESP32 #2:** The smartphone sends directional control requests through the **Blynk application over Wi-Fi**. This is not a Bluetooth control link.
- **ESP32 #2 → ATmega328PB:** The vehicle-side ESP32 passes control requests over a wired interface to the ATmega.
- **Front ultrasonic sensor → ATmega328PB:** The distance sensor connects directly to the ATmega to provide obstacle information for the forward-motion safety override.
- **ATmega328PB → Raspberry Pi 5 → vehicle drive:** The ATmega supplies the permitted control behavior to the on-vehicle Raspberry Pi, which controls the vehicle's drive system.

The overall on-vehicle wiring and controller path are based on the team's reported integrated MVP. The provided repository snapshot does **not** include the final pin-by-pin ATmega-to-Raspberry Pi/drive implementation.

### Power supply

The off-board ESP32 #1 and attached gesture sensor are supplied with power through a computer USB connection. ESP32 #2, the ATmega, Raspberry Pi, and other vehicle electronics are powered by the vehicle's internal power system. Motor power and controller power belong to the onboard system, not to the gesture controller's USB supply.

## Q2. Firmware Implementation: Application Logic and Critical Drivers (9 pts)

### 2.1 Gesture sensing and ESP32 #1 sender

The sender initializes the PAJ7620U2 with the Arduino `Wire` / I2C interface at 100 kHz and enables high-rate gesture detection. It translates gestures into single-character movement requests:

| PAJ7620U2 gesture | Command |
| --- | --- |
| UP | `F` (forward) |
| DOWN | `B` (backward) |
| LEFT | `L` (left) |
| RIGHT | `R` (right) |
| WAVE | `S` (stop) |

The sender runs Wi-Fi station mode and uses ESP-NOW on channel 1 with a registered broadcast peer. These behaviors are defined in `Esp32/Gesture_Sender.ino`.

### 2.2 Vehicle-side ESP32 #2 receiver and Blynk phone control

The receiver uses an ESP-NOW callback, a one-item FreeRTOS command queue, and four direction-output GPIOs: left = GPIO 6, up = GPIO 9, down = GPIO 11, and right = GPIO 12. It accepts only `F`, `B`, `L`, `R`, and `S`, clears the previous direction before applying another command, and includes a **1000 ms inactivity stop timeout**. These functions are visible in `Esp32/Gesture_Receiver.ino`.

The smartphone Blynk interface provides directional controls over Wi-Fi. The current vehicle demonstration uses the phone and gesture controls; however, the repository snapshot includes a separate Blynk prototype and ESP-NOW receiver, rather than the final fully merged deployed firmware.

### 2.3 ATmega sensing and safety policy; Raspberry Pi drive

For the integrated demonstration, the ATmega receives movement requests and ultrasonic distance readings, rejects unsafe forward motion, and passes permitted motion behavior toward the Raspberry Pi vehicle controller. **A nearby front obstacle blocks forward motion even when a forward command comes from Blynk or from the gesture sender.**

The repository contains ATmega I2C/UART drivers (`i2c.c/.h`, `uart.c/.h`) and a PAJ sensor driver (`paj7620u2.c/.h`) from subsystem testing. The final integrated ultrasonic-to-Pi control implementation is not present in the supplied snapshot, so the end-to-end behavior is based on the team's reported physical MVP demonstration.

![Safety override flowchart](images/safety_control_flowchart.png)

*Figure 2. Simplified safety-priority control flow from the four-wheel MVP PDF.*

**Implementation interfaces:** I2C (gesture sensor), ESP-NOW (ESP32-to-ESP32), Blynk/Wi-Fi (phone), ESP32 GPIO control outputs, ATmega distance measurement and safety logic, and the reported ATmega-to-Raspberry Pi drive-control path. Exact final pin allocation, obstacle threshold constant, physical transport to the Raspberry Pi, and measured latency still require confirmation from deployed code or bench measurements.

## Q3. Device Demonstration (14 pts)

### 3.1 Blynk Wi-Fi smartphone remote control

We demonstrated smartphone directional control using Blynk. The phone sends movement requests to ESP32 #2 over Wi-Fi; the control chain continues through the vehicle electronics to the four-wheel drive base. **Forward, left, and right movement** have been demonstrated. The initial dashboard and command prototype were documented in Sprint #1.

### 3.2 Wireless hand-gesture control

The PAJ7620U2 sensor is attached to off-board ESP32 #1. Gesture commands are sent over ESP-NOW to ESP32 #2 and then routed into the vehicle-control path. **Forward, left, and right movement** were demonstrated by gesture. Although the sender also includes backward and stop command codes, the current MVP evidence does not claim that all five motion behaviors have been fully validated on the physical vehicle.

![Gesture sender assembly and four-wheel vehicle](images/gesture_sender_and_robot.png)

*Figure 3. Gesture-sender assembly beside the integrated four-wheel robot.*

### 3.3 Front ultrasonic obstacle detection and automatic stopping

The vehicle's front ultrasonic sensor detects objects in its forward path. When the configured safety condition is triggered, the robot stops forward movement. While an obstacle remains in the safety range, **forward commands from both Blynk and the gesture sensor are overridden**. The MVP demonstrates this behavior functionally; it does not establish a calibrated stopping distance or measured stopping-time value.

![Four-wheel vehicle showing ultrasonic sensor and electronics](images/four_wheel_robot_ultrasonic.png)

*Figure 4. Integrated four-wheel vehicle, front ultrasonic sensor, breadboard, and onboard electronics.*

### Demonstration procedure

1. Show the Blynk interface and drive the robot forward, left, and right.
2. Show hand-gesture forward, left, and right commands using the separate PAJ7620U2/ESP32 #1 sender.
3. Put an obstacle in front of the ultrasonic sensor and observe the vehicle stop moving forward.
4. With the obstacle still present, request forward movement from the phone and then from the gesture sensor; confirm that neither overrides the safety stop.
5. Remove the obstacle and confirm that forward operation is allowed again.

## Q4. Software Requirements Specification (SRS) Status (10 pts)

The SRS IDs below are from the **original project proposal**. We distinguish demonstrated functionality, partial implementation, and requirements that have changed due to the move from Bluetooth to Blynk Wi-Fi / ESP-NOW.

| ID | Original requirement (condensed) | Current MVP status |
| --- | --- | --- |
| **SRS-01** | Execute forward, backward, left, right, and stop | **Partial.** Forward and left/right motion demonstrated. Obstacle-induced stop works; full backward and complete five-command physical verification are not confirmed. |
| **SRS-02** | Stop within 300 ms when front obstacle is closer than 20 cm | **Partial.** Forward stopping is demonstrated, but exact 20 cm detection and 300 ms stop time have not been measured. |
| **SRS-03** | Rear obstacle warning within 300 ms for obstacle closer than 20 cm | **Not demonstrated.** Rear warning is not part of the current shown MVP. |
| **SRS-04** | Bluetooth movement-command response within 200 ms | **Changed architecture / partial.** Blynk Wi-Fi operates the robot; original Bluetooth and 200 ms target are not validated. |
| **SRS-05** | Stop within 1 second of Bluetooth communication loss | **Partial code evidence.** ESP-NOW receiver includes a 1000 ms timeout; physical end-to-end communication-loss test is not documented. |
| **SRS-06** | Recognize/respond to at least four gestures within 500 ms | **Partial.** Sensor recognizes multiple gestures, and forward/turning vehicle actions work. Four complete responses and the 500 ms timing target are not measured. |
| **SRS-07** | Obstacle safety braking takes priority over forward commands | **Functionally demonstrated.** Safety override blocks Blynk and gesture forward commands near an obstacle. |
| **SRS-08** | Human detection and tracking using a YOLO model | **Standalone completed, not integrated into driving.** Raspberry Pi YOLO11 Nano and ByteTrack detection/tracking documented in Sprint #2; autonomous following remains pending. |

**Interpretation:** The strongest current integrated evidence supports the forward/turning portions of SRS-01/SRS-06 and the safety priority in SRS-07. SRS-08 has standalone computer-vision evidence. Timing, range, wireless-loss behavior, and the original Bluetooth-dependent language require further testing or formally approved revision.

## Q5. Hardware Requirements Specification (HRS) Status (10 pts)

These original HRS IDs are retained for traceability. The physical vehicle now uses a **four-wheel laboratory chassis** rather than the original two-drive-wheel-plus-caster (three-wheel) arrangement.

| ID | Original requirement (condensed) | Current MVP status |
| --- | --- | --- |
| **HRS-01** | Two independently driven DC motors and one passive caster wheel | **Changed mechanical implementation.** The lab-provided **four-wheel chassis** is assembled and moves; its specific drive arrangement is not verified in the available sources. |
| **HRS-02** | Front sensing detects obstacles at distances of at least 20 cm | **Functionally integrated.** The front ultrasonic sensor triggers forward stop; an exact 20 cm detection demonstration is not documented. |
| **HRS-03** | Rear sensing detects obstacles at distances of at least 20 cm | **Not demonstrated.** No validated rear obstacle sensing in the current MVP. |
| **HRS-04** | At least one analog sensor measured by MCU ADC | **Not demonstrated.** The gesture sensor uses I2C; the ultrasonic sensor alone does not establish ADC use. |
| **HRS-05** | PAJ7620U2 gesture recognition over I2C | **Met at subsystem level.** It is connected to off-board ESP32 #1 using I2C; sensor placement differs from the original MCU-centric proposal. |
| **HRS-06** | Bluetooth module exchanging MCU movement commands | **Changed implementation.** Gesture control uses ESP-NOW and phone control uses Blynk over Wi-Fi; Bluetooth is not claimed. |
| **HRS-07** | Independent control of two DC motors and a buzzer | **Partial.** Vehicle movement is integrated through onboard Raspberry Pi/drive electronics; independent channel and buzzer operation are not documented. |

### Additional integrated hardware

- ESP32 #1 off-board gesture sender, powered by computer USB.
- ESP32 #2 receiver on vehicle, powered by onboard source.
- ATmega328PB microcontroller for command/safety logic.
- Raspberry Pi 5 incorporated into the laboratory vehicle.
- PAJ7620U2 hand-gesture sensor and front ultrasonic distance sensor.
- Breadboard, jumper wiring, vehicle electronics, motor drive, and four-wheel chassis.

![Gesture remote electronics closeup](images/gesture_remote_closeup.png)

*Figure 5. Gesture remote electronics and sensor connections.*

## Q6. Remaining Project Elements: Mechanics and GUI (4 pts)

### Mechanical integration

The current four-wheel laboratory chassis carries the motor system and vehicle control electronics. A front ultrasonic sensor and prototype breadboard/wiring are installed. The exposed wires are useful for active debugging but still need more permanent routing, strain relief, secure module mounting, and final casework or presentation packaging.

### Smartphone graphical interface

Blynk is the working phone-based graphical user interface. Direction buttons provide Wi-Fi movement control. The separate gesture remote offers a second, hands-free input method through ESP-NOW and is not dependent on the phone interface.

![Blynk mobile control dashboard](images/blynk_mobile_gui.png)

*Figure 6. Blynk directional-control mobile GUI from Sprint #1.*

### Other explored functions

The repository includes Raspberry Pi camera work, YOLO-based person detection, ByteTrack tracking, and exploratory human-following scripts. These are **not** claimed as a complete autonomous-following driving mode in the present MVP. The original rear obstacle warning, optional display, and finished enclosure are also beyond the currently demonstrated scope.

## Q7. Riskiest Remaining Part of the Project (4 pts)

**Primary risk — reliable multi-controller integration while maintaining safety.** The system involves two ESP32 boards, an ATmega328PB, and a Raspberry Pi. Lost or stale wireless commands, inconsistent control arbitration, controller timing, loose wiring, or voltage/power instability could cause unintended movement unless the safety override has precedence across every command source.

**Mitigation plan:**

1. Maintain obstacle safety priority independently of the active phone or gesture input.
2. Repeatedly test obstacle appearance/disappearance while alternating input methods, and measure both stopping distance and delay.
3. Test actual vehicle behavior on communications loss; do not assume that the code's 1000 ms receiver timeout proves system-level performance.
4. Secure and label wiring, check ground and voltage compatibility, and monitor robot power during motor operation.
5. Integrate autonomous camera-based following only after core manual control and safety behavior are reliable.

## Q8. Questions / Help Requested from the Teaching Team (0 pts)

There is no immediate hardware assistance required for the current MVP. We would appreciate confirmation on whether the change from **Bluetooth** to **Blynk Wi-Fi / ESP-NOW** must be formally documented as an SRS/HRS revision, and whether an alternative is acceptable for the originally proposed **analog/ADC sensor** requirement.

## Q9. Submission Notes (0 pts)

This README mirrors the latest eight-page four-wheel MVP PDF by rubric question Q1–Q8. Q3 in the PDF extends across two pages. The rubric screenshot does not include detailed Q9 submission instructions, so the course's specific submission rules should be followed independently.

## Evidence and source notes

This README is adapted from `ESE5190_Team21_MVP_Demo_Four_Wheel.pdf`. It draws on the originally uploaded team repository archive, including the original `README.md` requirements table, `Sprint1.md`, `sprint #2.md`, `Esp32/Gesture_Sender.ino`, `Esp32/Gesture_Receiver.ino`, PAJ7620U2/MPLAB firmware, Raspberry Pi vision scripts, and prototype photos.

**Evidence boundary:** The reported integrated Blynk/gesture/ultrasonic vehicle operation and the updated controller topology come from the team's description and demo. Exact end-to-end firmware, ATmega–Raspberry Pi physical interface, threshold values, measured timing, and independent motor/buzzer verification were not provided and are not asserted as tested.
