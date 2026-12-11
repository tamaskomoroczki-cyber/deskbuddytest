#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "face/FaceEngine.h"

// A már használt TFT pinekhez nem nyúlunk
#define TFT_CS   10
#define TFT_RST  12
#define TFT_DC   9
#define TFT_MOSI 8
#define TFT_SCLK 7

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
FaceEngine face(tft);

void setup() {
    Serial.begin(115200);
    delay(200);

    tft.initR(INITR_BLACKTAB);
    tft.setRotation(3);
    tft.fillScreen(ST77XX_BLACK);

    face.begin();
    Serial.println("Desk Buddy display test started");
}

void loop() {
    face.update();
    delay(16);
}
