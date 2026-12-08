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
