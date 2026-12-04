#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL2xgdgCHpp"
#define BLYNK_TEMPLATE_NAME "ESE5190"
#define BLYNK_AUTH_TOKEN "hK33n7srGkJajCnw4Duv1DMmj3pR4iI_"

// #define MY_SSID     "AirPennNet-Device"
// #define MY_PASSWORD "penn1740wifi"

// #define MY_SSID     "Paloma Resident"
// #define MY_PASSWORD "Dragons*3600"

#define MY_SSID "ANOVA"
#define MY_PASSWORD "BettingIncidents"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_arduino_version.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

// GPIO configuration
#define BUTTON_PIN_LEFT     6
#define BUTTON_PIN_UP       9
#define BUTTON_PIN_DOWN     11
#define BUTTON_PIN_RIGHT    12

#define STOP_TIMEOUT       1000
#define RECONNECT_INTERVAL 5000

enum ControlMode
{
    NONE,
    BLYNK_CONTROL,
    GESTURE_CONTROL
};

ControlMode controlMode = NONE;

unsigned long lastCommandTime = 0;
unsigned long lastReconnectTime = 0;

char activeCommand = 'S';

QueueHandle_t commandQueue = NULL;


// ==================== Stop ====================

void StopAll()
{
    digitalWrite(BUTTON_PIN_LEFT, LOW);
    digitalWrite(BUTTON_PIN_UP, LOW);
    digitalWrite(BUTTON_PIN_DOWN, LOW);
    digitalWrite(BUTTON_PIN_RIGHT, LOW);

    activeCommand = 'S';
    controlMode = NONE;
}

// ==================== Gesture Control ====================

void processCommand(char command)
{
    // Ignore idle gesture STOP while Blynk is controlling
    if (command == 'S')
    {
        if (controlMode == GESTURE_CONTROL)
        {
            StopAll();
            Serial.println("Gesture: STOP");
        }

        return;
    }

    lastCommandTime = millis();

    // Refresh timeout without changing GPIO outputs
    if (controlMode == GESTURE_CONTROL &&
        command == activeCommand)
    {
        return;
    }

    StopAll();

    switch (command)
    {
        case 'L':
            digitalWrite(BUTTON_PIN_LEFT, HIGH);
            digitalWrite(BUTTON_PIN_UP, HIGH);
            break;

        case 'F':
            digitalWrite(BUTTON_PIN_UP, HIGH);
            break;

        case 'B':
            digitalWrite(BUTTON_PIN_DOWN, HIGH);
            break;

        case 'R':
            digitalWrite(BUTTON_PIN_RIGHT, HIGH);
            digitalWrite(BUTTON_PIN_UP, HIGH);
            break;

        default:
            return;
    }

    activeCommand = command;
    controlMode = GESTURE_CONTROL;

    Serial.print("Gesture: ");
    Serial.println(command);
}


// ==================== ESP-NOW Callback ====================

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
        return;

    char command = (char)data[0];

    switch (command)
    {
        case 'F':
        case 'B':
        case 'L':
        case 'R':
        case 'S':

            xQueueOverwrite(commandQueue, &command);
            break;

        default:
            break;
    }
}


// ==================== Blynk Control ====================

void BlynkControl(uint8_t pin, int state)
{
    if (state != 0)
    {
        if (controlMode != BLYNK_CONTROL)
        {
            StopAll();
            controlMode = BLYNK_CONTROL;
        }

        // Prevent opposite directions
        if (pin == BUTTON_PIN_LEFT)
            digitalWrite(BUTTON_PIN_RIGHT, LOW);

        if (pin == BUTTON_PIN_RIGHT)
            digitalWrite(BUTTON_PIN_LEFT, LOW);

        if (pin == BUTTON_PIN_UP)
            digitalWrite(BUTTON_PIN_DOWN, LOW);

        if (pin == BUTTON_PIN_DOWN)
            digitalWrite(BUTTON_PIN_UP, LOW);

        digitalWrite(pin, HIGH);
    }
    else
    {
        if (controlMode == BLYNK_CONTROL)
            digitalWrite(pin, LOW);
    }

    Serial.print("Blynk GPIO ");
    Serial.print(pin);
    Serial.print(": ");
    Serial.println(state);
}


// Left
BLYNK_WRITE(V0)
{
    BlynkControl(BUTTON_PIN_LEFT, param.asInt());
}


// Forward
BLYNK_WRITE(V1)
{
    BlynkControl(BUTTON_PIN_UP, param.asInt());
}


// Backward
BLYNK_WRITE(V2)
{
    BlynkControl(BUTTON_PIN_DOWN, param.asInt());
}


// Right
BLYNK_WRITE(V3)
{
    BlynkControl(BUTTON_PIN_RIGHT, param.asInt());
}


BLYNK_CONNECTED()
{
    if (controlMode != GESTURE_CONTROL)
        StopAll();

    Blynk.virtualWrite(V0, 0);
    Blynk.virtualWrite(V1, 0);
    Blynk.virtualWrite(V2, 0);
    Blynk.virtualWrite(V3, 0);

    Serial.println("Blynk connected!");
}


// ==================== Setup ====================

void setup()
{
    Serial.begin(9600);

    pinMode(BUTTON_PIN_LEFT, OUTPUT);
    pinMode(BUTTON_PIN_UP, OUTPUT);
    pinMode(BUTTON_PIN_DOWN, OUTPUT);
    pinMode(BUTTON_PIN_RIGHT, OUTPUT);

    StopAll();

    delay(1000);

    Serial.println("========================");
    Serial.println("Blynk + Gesture Receiver");
    Serial.println("========================");

    // Initialize command queue
    commandQueue = xQueueCreate(1, sizeof(char));

    if (commandQueue == NULL)
    {
        Serial.println("Queue INIT FAILED");

        while (1)
            delay(1000);
    }

    // Connect to WiFi
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.begin(MY_SSID, MY_PASSWORD);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected!");

    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    Serial.print("Receiver MAC: ");
    Serial.println(WiFi.macAddress());

    Serial.print("WiFi channel: ");
    Serial.println(WiFi.channel());

    // Initialize ESP-NOW
    if (esp_now_init() != ESP_OK)
    {
        Serial.println("ESP-NOW INIT FAILED");

        while (1)
            delay(1000);
    }

    // Register ESP-NOW callback
    if (esp_now_register_recv_cb(onDataRecv) != ESP_OK)
    {
        Serial.println("Callback INIT FAILED");

        while (1)
            delay(1000);
    }

    Serial.println("ESP-NOW INIT OK");

    // Initialize Blynk
    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect(3000);

    Serial.println("Receiver READY");
}


// ==================== Main Loop ====================

void loop()
{
    char command;

    // Process ESP-NOW commands
    if (xQueueReceive(
            commandQueue,
            &command,
            0) == pdTRUE)
    {
        processCommand(command);
    }

    // Gesture safety timeout
    if (controlMode == GESTURE_CONTROL &&
        millis() - lastCommandTime >= STOP_TIMEOUT)
    {
        StopAll();
        Serial.println("Gesture TIMEOUT: STOP");
    }

    // WiFi connection management
    if (WiFi.status() != WL_CONNECTED)
    {
        if (controlMode == BLYNK_CONTROL)
            StopAll();

        if (controlMode != GESTURE_CONTROL &&
            millis() - lastReconnectTime >= RECONNECT_INTERVAL)
        {
            lastReconnectTime = millis();
            WiFi.reconnect();
        }
    }
    else
    {
        if (Blynk.connected())
        {
            Blynk.run();
        }
        else
        {
            if (controlMode == BLYNK_CONTROL)
                StopAll();

            if (controlMode != GESTURE_CONTROL &&
                millis() - lastReconnectTime >= RECONNECT_INTERVAL)
            {
                lastReconnectTime = millis();

                Serial.print("WiFi channel: ");
                Serial.println(WiFi.channel());

                Blynk.connect(100);
            }
        }
    }

    delay(1);
}