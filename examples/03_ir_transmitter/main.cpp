#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

constexpr uint16_t IR_SEND_PIN = 12;
constexpr uint32_t CMD_ON = 0xFFA25D;
constexpr uint32_t CMD_OFF = 0xFFE21D;
constexpr uint32_t INTERVAL = 5000;
IRsend irsend(IR_SEND_PIN);

void setup() {
    Serial.begin(115200);
    irsend.begin();
    Serial.println("IR Transmitter ready!");
}

void loop() {
    Serial.println("Sending ON");
    irsend.sendNEC(CMD_ON, 32);
    delay(INTERVAL);
    Serial.println("Sending OFF");
    irsend.sendNEC(CMD_OFF, 32);
    delay(INTERVAL);
}
