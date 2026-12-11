#include "FaceEngine.h"

namespace {
constexpr uint16_t BLACK = 0x0000;
constexpr uint16_t CYAN  = 0x07FF;
constexpr uint16_t WHITE = 0xFFFF;
}

FaceEngine::FaceEngine(Adafruit_GFX& d) : display(d) {}

void FaceEngine::begin() {
    randomSeed(esp_random());
    const uint32_t now = millis();
    nextLook = now + 1200;
    nextBlink = now + 1800;
    nextDemoExpression = now + 4500;
    render();
}

void FaceEngine::setExpression(Expression value) {
    if (expression == value) return;
    expression = value;
    dirty = true;
}

void FaceEngine::update() {
    const uint32_t now = millis();
    updateEyes(now);
    updateBlink(now);

    // Kijelzőteszt: néhány másodpercenként váltogatja a mimikát.
    if ((int32_t)(now - nextDemoExpression) >= 0) {
        static const Expression demo[] = {
            Expression::NEUTRAL, Expression::HAPPY,
            Expression::CURIOUS, Expression::SURPRISED,
            Expression::THINKING, Expression::SLEEPY,
            Expression::EXCITED, Expression::CONFUSED
        };
        static uint8_t index = 0;
        expression = demo[index++ % (sizeof(demo) / sizeof(demo[0]))];
        nextDemoExpression = now + 4200;
        dirty = true;
    }

    if (dirty && (uint32_t)(now - lastFrame) >= 45) {
        render();
        lastFrame = now;
        dirty = false;
    }
}

void FaceEngine::updateEyes(uint32_t now) {
    if ((int32_t)(now - nextLook) >= 0) {
        targetX = random(-5, 6);
        targetY = random(-3, 4);
        nextLook = now + random(1300, 2800);
    }

    if ((uint32_t)(now - lastMotion) >= 28) {
        if (eyeX < targetX) ++eyeX;
        else if (eyeX > targetX) --eyeX;
        if (eyeY < targetY) ++eyeY;
        else if (eyeY > targetY) --eyeY;
        lastMotion = now;
        dirty = true;
    }
}

void FaceEngine::updateBlink(uint32_t now) {
    if (!blinking && (int32_t)(now - nextBlink) >= 0) {
        blinking = true;
        blinkStarted = now;
        dirty = true;
    }
    if (blinking && (uint32_t)(now - blinkStarted) >= 140) {
        blinking = false;
        nextBlink = now + random(1800, 4300);
        dirty = true;
    }
}

void FaceEngine::render() {
    const int cx = display.width() / 2;
    const int cy = display.height() / 2;

    display.fillScreen(BLACK);
    // Small status accent
    display.drawFastHLine(8, 8, display.width() - 16, 0x03EF);
    drawEyes(cx, cy);
    drawMouth(cx, cy + 37);
    display.drawFastHLine(8, display.height() - 9, display.width() - 16, 0x03EF);
}

void FaceEngine::drawEyes(int cx, int cy) {
    int w = 30, h = 38, y = cy - 25;
    if (expression == Expression::SLEEPY) { h = 17; y += 11; }
    if (expression == Expression::HAPPY || expression == Expression::EXCITED) {
        h = 25; y += 7;
    }
    if (expression == Expression::SURPRISED) { w = 34; h = 43; }

    const int lx = cx - 39;
    const int rx = cx + 9;

    if (blinking) {
        display.drawRoundRect(lx, y + h/2 - 2, w, 5, 2, CYAN);
        display.drawRoundRect(rx, y + h/2 - 2, w, 5, 2, CYAN);
        return;
    }

    display.fillRoundRect(lx, y, w, h, 10, CYAN);
    display.fillRoundRect(rx, y, w, h, 10, CYAN);

    if (expression != Expression::SLEEPY) {
        display.fillCircle(lx + w/2 + eyeX, y + h/2 + eyeY, 5, BLACK);
        display.fillCircle(rx + w/2 + eyeX, y + h/2 + eyeY, 5, BLACK);
        display.fillCircle(lx + w/2 + eyeX - 1, y + h/2 + eyeY - 2, 1, WHITE);
        display.fillCircle(rx + w/2 + eyeX - 1, y + h/2 + eyeY - 2, 1, WHITE);
    }
}

void FaceEngine::drawMouth(int cx, int cy) {
    switch (expression) {
        case Expression::HAPPY:
        case Expression::EXCITED:
            display.drawLine(cx-12, cy, cx, cy+7, CYAN);
            display.drawLine(cx, cy+7, cx+12, cy, CYAN);
            break;
        case Expression::SAD:
            display.drawLine(cx-12, cy+5, cx, cy-2, CYAN);
            display.drawLine(cx, cy-2, cx+12, cy+5, CYAN);
            break;
        case Expression::SURPRISED:
        case Expression::SPEAKING:
            display.drawEllipse(cx, cy+2, 6, 9, CYAN);
            break;
        case Expression::CONFUSED:
            display.drawLine(cx-10, cy, cx+10, cy+3, CYAN);
            break;
        case Expression::ANGRY:
            display.drawLine(cx-11, cy+2, cx+11, cy+2, CYAN);
            break;
        case Expression::THINKING:
            display.drawPixel(cx+7, cy, CYAN);
            display.drawPixel(cx+10, cy+2, CYAN);
            break;
        default:
            display.drawFastHLine(cx-9, cy, 18, CYAN);
            break;
    }
}
