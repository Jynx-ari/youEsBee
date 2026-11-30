#ifndef PAYLOAD_ENGINE_H
#define PAYLOAD_ENGINE_H

#include <Arduino.h>
#include <LittleFS.h>
#include <USBHIDKeyboard.h>

extern USBHIDKeyboard Keyboard;

enum HostOS { OS_UNKNOWN = 0, OS_WINDOWS, OS_LINUX };

// Set to true by the USB GET_REPORT callback when Linux is detected
extern volatile bool g_linux_detected;
extern volatile uint32_t g_usb_mount_time;

void payload_engine_init();
HostOS detect_os();
void execute_payload_for_os(HostOS os);

// Hot path
void type_string_fast(const char* str);
void execute_base64_windows(const char* path);
void execute_base64_linux(const char* path);

#endif