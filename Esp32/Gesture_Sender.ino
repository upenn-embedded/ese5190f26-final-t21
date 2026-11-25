
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <DFRobot_PAJ7620U2.h>

#define WIFI_CHANNEL 1
#define PAJ_ADDRESS  0x73

DFRobot_PAJ7620U2 paj(&Wire);

// ESP-NOW broadcast address
uint8_t receiverAddress[] = {
    0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF
};

// Send command to ESP32 receiver
void sendCommand(char command)
{
    esp_err_t result = esp_now_send(
        receiverAddress,
        (uint8_t *)&command,
        sizeof(command)
    );

    Serial.print("Send: ");
    Serial.print(command);

    if (result == ESP_OK)
    {
        Serial.println(" | QUEUED");
    }
    else
    {
        Serial.print(" | FAILED: ");
        Serial.println(result);
    }
}

void setup()
{
    Serial.begin(9600);
    delay(2000);

    Serial.println("========================");
    Serial.println("ESP32 Gesture Sender");
    Serial.println("========================");

    // Enable I2C power and pull-ups
    pinMode(7, OUTPUT);
    digitalWrite(7, HIGH);
    delay(500);

    // Initialize default hardware I2C
    Wire.begin();
    Wire.setClock(100000);
    delay(500);

    Serial.print("SDA: ");
    Serial.println(SDA);

    Serial.print("SCL: ");
    Serial.println(SCL);

    // Initialize gesture sensor
    while (true)
    {
        int result = paj.begin();

        if (result == 0)
        {
            Serial.println("Sensor INIT OK");
            break;
        }

        Serial.print("Sensor INIT FAILED: ");
        Serial.println(result);

        delay(1000);
    }

    paj.setGestureHighRate(true);

    // Initialize WiFi station mode
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(false);
    delay(500);

    // Set ESP-NOW channel
    if (esp_wifi_set_channel(
        WIFI_CHANNEL,
        WIFI_SECOND_CHAN_NONE) != ESP_OK)
    {
        Serial.println("Channel setup FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    Serial.print("Sender MAC: ");
    Serial.println(WiFi.macAddress());

    // Initialize ESP-NOW
    if (esp_now_init() != ESP_OK)
    {
        Serial.println("ESP-NOW INIT FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    // Register broadcast peer
    esp_now_peer_info_t peerInfo = {};

    memcpy(
        peerInfo.peer_addr,
        receiverAddress,
        6
    );

    peerInfo.channel = WIFI_CHANNEL;
    peerInfo.ifidx = WIFI_IF_STA;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK)
    {
        Serial.println("Add Peer FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    Serial.println("ESP-NOW INIT OK");
    Serial.println("Sender READY");

    // Initial stop command
    sendCommand('S');
}

void loop()
{
    auto gesture = paj.getGesture();

    char command = '\0';

    switch (gesture)
    {
        case DFRobot_PAJ7620U2::eGestureUp:
            command = 'F';
            Serial.println("Gesture: UP");
            break;

        case DFRobot_PAJ7620U2::eGestureDown:
            command = 'B';
            Serial.println("Gesture: DOWN");
            break;

        case DFRobot_PAJ7620U2::eGestureLeft:
            command = 'L';
            Serial.println("Gesture: LEFT");
            break;

        case DFRobot_PAJ7620U2::eGestureRight:
            command = 'R';
            Serial.println("Gesture: RIGHT");
            break;

        case DFRobot_PAJ7620U2::eGestureWave:
            command = 'S';
            Serial.println("Gesture: STOP");
            break;

        default:
            break;
    }

    if (command != '\0')
    {
        sendCommand(command);
        delay(100);
    }

    delay(20);
}
