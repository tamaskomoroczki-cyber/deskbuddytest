# Desk Buddy display test

This is a display-only test firmware for ESP32-S3 N16R8 and ST7735S 128x160 TFT.

It animates eye movement, blinking, and cycles through several facial expressions.
No microphone, speaker, camera, Wi-Fi AI, or memory features are included yet.

## Existing TFT pin assignment

- CS: GPIO 10
- RST: GPIO 12
- DC: GPIO 9
- MOSI: GPIO 8
- SCLK: GPIO 7
- Rotation: 3

The existing TFT pin assignment is preserved.
