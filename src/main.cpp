#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <LittleFS.h>

#include "wifi_config.h"
#include "ir_commands.h"

constexpr uint16_t IR_SEND_PIN = 12;

ESP8266WebServer server(80);
IRsend irsend(IR_SEND_PIN);

void handleCommands() {
    String json = "[";

    for (size_t i = 0; i < IR_COMMAND_COUNT; i++) {
        if (i > 0) json += ",";

        json += "\"";
        json += IR_COMMANDS[i].name;
        json += "\"";
    }

    json += "]";

    server.send(200, "application/json", json);
}

void handleSendCommand() {
    String command = server.uri().substring(10);

    for (const auto& item : IR_COMMANDS) {
        if (command == item.name) {
            irsend.sendNEC(item.code, 32);

            Serial.println("Sending: " + command);

            server.send(
                200,
                "application/json",
                "{\"success\":true}"
            );

            return;
        }
    }

    server.send(
        404,
        "application/json",
        "{\"error\":\"Unknown command\"}"
    );
}

void setup() {
    Serial.begin(115200);
    irsend.begin();

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    if (LittleFS.begin()) {
        Serial.println("LittleFS mounted");

        Dir dir = LittleFS.openDir("/");

        while (dir.next()) {
            Serial.printf("File: %s, Size: %u bytes\n",
                          dir.fileName().c_str(),
                          dir.fileSize());
        }

        server.serveStatic("/", LittleFS, "/index.html");
        server.serveStatic("/style.css", LittleFS, "/style.css");
        server.serveStatic("/app.js", LittleFS, "/app.js");
    } else {
        Serial.println("LittleFS mount failed!");
    }

    server.on("/api/commands", HTTP_GET, handleCommands);

    server.onNotFound([]() {
        if (server.method() == HTTP_POST &&
            server.uri().startsWith("/api/send/")) {
            handleSendCommand();
        } else {
            server.send(404, "text/plain", "Not found");
        }
    });

    server.begin();
    Serial.println("HTTP server started");
}

void loop() {
    server.handleClient();
}
