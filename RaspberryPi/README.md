# PAJ7620U2 terminal test

This Raspberry Pi test reads the PAJ7620U2 over I2C and prints `左转` or `右转`
for those gestures. It does not drive GPIO outputs yet.

## Wiring and run

- Enable I2C on the Pi and connect SDA to GPIO2 (physical pin 3), SCL to GPIO3
  (physical pin 5), and sensor ground to Pi ground.
- Make sure the sensor's I2C pull-ups are at 3.3 V. Use a bidirectional level
  shifter if the sensor module pulls SDA/SCL up to 5 V.
- Install `smbus2` if needed (`sudo apt install python3-smbus2`), then run:

  ```sh
  python3 RaspberryPi/paj7620u2_terminal.py
  ```

The default I2C bus is 1 and the sensor address is `0x73`. Check for it with
`i2cdetect -y 1`; the address should appear before starting the script. Use
`Ctrl+C` to stop.

## Live camera preview

To see the connected Pi camera in a browser on the same machine, run:

```sh
python3 RaspberryPi/camera_preview.py
```

Open `http://127.0.0.1:8000/`. The preview server listens on localhost only and
stops when you press `Ctrl+C`.

## YOLO to ATmega steering signals

`human_tracking_AI/4_track_person.py` runs YOLO/ByteTrack continuously, even
when no browser is viewing it, and serves the annotated camera view at
`http://127.0.0.1:8000/`. Forward that port in VS Code when viewing from a
separate computer. It prints the selected person's direction and drives two
Raspberry Pi GPIO outputs:

- BCM GPIO17: left
- BCM GPIO27: right
- BCM GPIO22: forward while a person is detected

On the Pi 40-pin header, BCM GPIO17 is physical pin 11, BCM GPIO27 is
physical pin 13, and BCM GPIO22 is physical pin 15. For direct GPIO-to-input
wiring:

```text
Pi pin 11 (GPIO17) -- ATmega PD4 (left)
Pi pin 13 (GPIO27) -- ATmega PC1 (right)
Pi pin 15 (GPIO22) -- ATmega PC2 (forward)
Pi GND ------------ ATmega GND
```

The Pi outputs and ATmega inputs are active-high. The ATmega firmware must
leave its internal pull-ups disabled on PD4, PC1, and PC2. Add a 10 kOhm
pull-down from each ATmega input to ground so the command stays low while the
Pi boots or the script is stopped. These are one-way
connections from Pi outputs to ATmega inputs; do not connect any 5 V ATmega
output to a Pi GPIO. Verify the PD4 and PC1 package pin locations against the
exact ATmega board before wiring.

In `PAJ7620U2_MPlab/main.c`, these signals are read on ATmega328PB `PD4`
(left), `PC1` (right), and `PC2` (forward). The vehicle ESP32 mode output
selects which control source the ATmega reads: existing ESP32 controls in
manual mode, or Pi follow GPIOs in auto mode. The Pi forward request remains
subject to the ATmega ultrasonic obstacle stop logic.

Connect Pi and ATmega grounds together, but power each board from its own
supply.

The ESP32 receiver drives ATmega PD7 from GPIO4 to select the source:
low=manual control, high=Pi auto-follow. Add a 10 kOhm pull-down from PD7 to
ground. A clockwise PAJ gesture toggles this output. The receiver continues to
use its existing Wi-Fi/Blynk and ESP-NOW connections.
