#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

constexpr uint16_t IR_RECEIVE_PIN = 14;
IRrecv irrecv(IR_RECEIVE_PIN);
decode_results results;

void setup() {
    Serial.begin(115200);
    irrecv.enableIRIn();
    Serial.println("IR Receiver ready!");
}

void loop() {
    if (irrecv.decode(&results)) {
        Serial.println(resultToHumanReadableBasic(&results));
        Serial.println(resultToSourceCode(&results));
        irrecv.resume();
    }
    delay(10);
}
