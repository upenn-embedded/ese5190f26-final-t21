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
