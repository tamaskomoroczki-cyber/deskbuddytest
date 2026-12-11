#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>

enum class Expression : uint8_t {
    NEUTRAL, HAPPY, SAD, ANGRY, SURPRISED,
    SLEEPY, CURIOUS, THINKING, LISTENING,
    SPEAKING, CONFUSED, EXCITED
};

class FaceEngine {
public:
    explicit FaceEngine(Adafruit_GFX& display);
    void begin();
    void setExpression(Expression expression);
    void update();

private:
    Adafruit_GFX& display;
    Expression expression = Expression::NEUTRAL;

    int eyeX = 0, eyeY = 0;
    int targetX = 0, targetY = 0;
    uint32_t nextLook = 0, nextBlink = 0, blinkStarted = 0;
    uint32_t lastMotion = 0, lastFrame = 0, nextDemoExpression = 0;
    bool blinking = false;
    bool dirty = true;

    void updateEyes(uint32_t now);
    void updateBlink(uint32_t now);
    void render();
    void drawEyes(int cx, int cy);
    void drawMouth(int cx, int cy);
};
