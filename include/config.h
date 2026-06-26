#pragma once

// WiFi credentials: set to your AP values
#define WIFI_SSID  "Netgear96"
#define WIFI_PASS  "Brightvase764"
// #define WIFI_SSID  "SSId-IoT"
// #define WIFI_PASS  "EsseEsseIdIoTi"

// Number of stripes
#define NUM_STRIPES 6

// Pin definitions (must be PWM-capable for LEDC)
#define STRIPE_PIN0 2
#define STRIPE_PIN1 4
#define STRIPE_PIN2 16
#define STRIPE_PIN3 17
#define STRIPE_PIN4 5
#define STRIPE_PIN5 18

// PWM settings
#define PWM_FREQ_HZ 5000
#define PWM_DUTY_RES_BITS 8  // 8 bits -> 0..255
