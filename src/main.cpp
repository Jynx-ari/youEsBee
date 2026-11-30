#include <Arduino.h>
#include <LittleFS.h>
#include <Preferences.h>

#include "exescript.h"        // brings in USB.h, USBHIDKeyboard.h, rgb_control.h, setup_usb(), Keyboard extern
#include "wifi_server.h"
#include "payload_engine.h"

// NOTE: Do NOT redefine Keyboard here — it's defined in exescript.cpp.

Preferences prefs;

static void run_armed_payload() {
    prefs.begin("wifiexe", true);
    bool armed = prefs.getBool("armed", false);
    prefs.end();
    if (!armed) return;

    // Wait for USB host to fully mount before typing
    while (!tud_mounted()) { delay(10); }
    g_usb_mount_time = millis();

    HostOS os = detect_os();
    Serial.printf("[+] Detected OS: %d\n", os);
    execute_payload_for_os(os);
}

void setup() {
    Serial.begin(115200);

    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed");
    } else {
        Serial.println("LittleFS mounted");
    }

    payload_engine_init();

    // RGB init — if this line fails, replace with the actual init function
    // declared in rgb_control.h (check that file).
    // led_idle(0, 0, 0);

    setup_usb();
    setup_WiFi();

    run_armed_payload();
}

void loop() {
    delay(1000);
}