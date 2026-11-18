
#include <Wire.h>
#include <DFRobot_PAJ7620U2.h>

DFRobot_PAJ7620U2 sensor(&Wire);
bool ready = false;

void setup() {
  Serial.begin(115200);
  delay(2000);

  Wire.begin();
  Wire.setClock(100000);

  Serial.println("PAJ7620U2 Test");

  Wire.beginTransmission(0x73);
  if (Wire.endTransmission() != 0) {
    Serial.println("Sensor not found at 0x73");
    return;
  }

  Serial.println("Sensor detected");

  if (sensor.begin() != 0) {
    Serial.println("Initialization failed");
    return;
  }

  sensor.setGestureHighRate(true);
  ready = true;
  Serial.println("Initialization OK");
}

void loop() {
  if (!ready) {
    delay(1000);
    return;
  }

  auto gesture = sensor.getGesture();

  if (gesture != DFRobot_PAJ7620U2::eGestureNone) {
    Serial.print("Gesture: ");
    Serial.println(sensor.gestureDescription(gesture));
  }

  delay(40);
}
