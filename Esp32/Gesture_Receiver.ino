
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_arduino_version.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

// Original Blynk GPIO configuration
#define BUTTON_PIN_LEFT     6
#define BUTTON_PIN_UP       9
#define BUTTON_PIN_DOWN     11
#define BUTTON_PIN_RIGHT    12

#define WIFI_CHANNEL 1

// Automatic stop timeout (milliseconds)
const unsigned long STOP_TIMEOUT = 1000;

unsigned long lastCommandTime = 0;

char activeCommand = 'S';

QueueHandle_t commandQueue = NULL;


// Stop all directions
void StopAll()
{
    digitalWrite(BUTTON_PIN_LEFT, LOW);
    digitalWrite(BUTTON_PIN_UP, LOW);
    digitalWrite(BUTTON_PIN_DOWN, LOW);
    digitalWrite(BUTTON_PIN_RIGHT, LOW);

    activeCommand = 'S';
}

//hK33n7srGkJajCnw4Duv1DMmj3pR4iI_
//penn1740wifi
// Execute received command
void processCommand(char command)
{
    lastCommandTime = millis();

    Serial.print("Received: ");
    Serial.println(command);

    // Refresh timeout for repeated commands
    if (command == activeCommand)
    {
        return;
    }

    // Clear previous direction
    StopAll();

    switch (command)
    {
        case 'L':
            digitalWrite(BUTTON_PIN_LEFT, HIGH);
            Serial.println("LEFT: 1");
            break;

        case 'F':
            digitalWrite(BUTTON_PIN_UP, HIGH);
            Serial.println("FORWARD: 1");
            break;

        case 'B':
            digitalWrite(BUTTON_PIN_DOWN, HIGH);
            Serial.println("BACKWARD: 1");
            break;

        case 'R':
            digitalWrite(BUTTON_PIN_RIGHT, HIGH);
            Serial.println("RIGHT: 1");
            break;

        case 'S':
            Serial.println("STOP");
            return;

        default:
            return;
    }

    activeCommand = command;
}


// ESP-NOW receive callback
// Compatible with ESP32 Arduino Core 2.x / 3.x

#if ESP_ARDUINO_VERSION_MAJOR >= 3

void onDataRecv(
    const esp_now_recv_info_t *info,
    const uint8_t *data,
    int len)

#else

void onDataRecv(
    const uint8_t *mac,
    const uint8_t *data,
    int len)

#endif
{
    if (data == NULL || len != 1)
    {
        return;
    }

    char command = (char)data[0];

    switch (command)
    {
        case 'F':
        case 'B':
        case 'L':
        case 'R':
        case 'S':

            xQueueOverwrite(
                commandQueue,
                &command
            );

            break;

        default:
            break;
    }
}


void setup()
{
    Serial.begin(9600);

    // Initialize original GPIO outputs
    pinMode(BUTTON_PIN_LEFT, OUTPUT);
    pinMode(BUTTON_PIN_UP, OUTPUT);
    pinMode(BUTTON_PIN_DOWN, OUTPUT);
    pinMode(BUTTON_PIN_RIGHT, OUTPUT);

    StopAll();

    delay(2000);

    Serial.println("========================");
    Serial.println("ESP32 Gesture Receiver");
    Serial.println("========================");

    // Initialize command queue
    commandQueue = xQueueCreate(
        1, sizeof(char)
    );

    if (commandQueue == NULL)
    {
        Serial.println("Queue INIT FAILED");

        while (1)
        {
            delay(1000);
        }
    }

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

    Serial.print("Receiver MAC: ");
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

    // Register receive callback
    if (esp_now_register_recv_cb(
        onDataRecv) != ESP_OK)
    {
        Serial.println("Callback INIT FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    Serial.println("ESP-NOW INIT OK");
    Serial.println("Receiver READY");
}


void loop()
{
    char command;

    // Receive and execute command
    if (xQueueReceive(
        commandQueue,
        &command,
        0) == pdTRUE)
    {
        processCommand(command);
    }

    // Automatic safety stop
    if (activeCommand != 'S' &&
        millis() - lastCommandTime >= STOP_TIMEOUT)
    {
        StopAll();
        Serial.println("TIMEOUT: STOP");
    }

    delay(5);
}
