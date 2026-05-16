#include <Arduino.h>
#include <Matter.h>
#include <Adafruit_NeoPixel.h>

// --- KONFIGURATION (C6 SuperMini) ---
#define LED_PIN       D1
#define TOUCH_PIN     D3
#define NUM_LEDS      3   
#define FADE_SPEED    5.0f

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
MatterEnhancedColorLight light;

// Fading Variablen
float fadeR = 0, fadeG = 0, fadeB = 0, fadeBrightness = 0;
bool lastTouchState = false;

// Tracking Variablen für Modus-Wechsel
espHsvColor_t lastHsv = {0, 0, 0};
uint16_t lastMireds = 0;
bool isWhiteMode = false;

// Konvertiert Mireds zu RGB
void miredsToRGB(uint16_t mireds, uint8_t &r, uint8_t &g, uint8_t &b) {
  if (mireds < 200) { r = 200; g = 230; b = 255; } 
  else if (mireds < 350) { r = 255; g = 255; b = 240; } 
  else { r = 255; g = 180; b = 100; }
}

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);
  strip.begin();

  // Matter starten (lädt automatisch den letzten Stand nach Stromausfall)
  light.begin(); 
  Matter.begin(); 

  // 1. Die wiederhergestellten Werte abfragen
  bool startPower = light.getOnOff();
  lastHsv = light.getColorHSV();
  lastMireds = light.getColorTemperature();
  espRgbColor_t startRgb = light.getColorRGB();

  // 2. Fading-Variablen SOFORT auf Zielwerte setzen (Instant-On)
  fadeR = startRgb.r;
  fadeG = startRgb.g;
  fadeB = startRgb.b;
  fadeBrightness = startPower ? lastHsv.v : 0.0f;

  // 3. LEDs einschalten, bevor der Loop beginnt
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color((int)fadeR, (int)fadeG, (int)fadeB));
  }
  strip.setBrightness((uint8_t)fadeBrightness);
  strip.show();

  Serial.println("C6 Matter Light bereit - Flott und Nativ!");
  Serial.print("QR-URL: "); Serial.println(Matter.getOnboardingQRCodeUrl());
}

void loop() {
  bool currentPower = light.getOnOff();
  espHsvColor_t currentHsv = light.getColorHSV();
  espRgbColor_t currentRgb = light.getColorRGB();
  uint16_t currentMireds = light.getColorTemperature();

  // --- LOGIK: WURDE WEISS ODER FARBE GEÄNDERT? ---
  if (currentMireds != lastMireds) {
    isWhiteMode = true;
    lastMireds = currentMireds;
    Serial.printf("[MATTER] Weißton gewählt: %d Mireds\n", currentMireds);
  }
  
  if (currentHsv.h != lastHsv.h || currentHsv.s != lastHsv.s) {
    isWhiteMode = false;
    lastHsv.h = currentHsv.h;
    lastHsv.s = currentHsv.s;
    Serial.printf("[MATTER] Farbe gewählt: H:%d S:%d\n", currentHsv.h, currentHsv.s);
  }

  // --- ZIELFARBE BESTIMMEN ---
  uint8_t targetR, targetG, targetB;
  if (isWhiteMode) {
    miredsToRGB(currentMireds, targetR, targetG, targetB);
  } else {
    targetR = currentRgb.r;
    targetG = currentRgb.g;
    targetB = currentRgb.b;
  }

  // --- TOUCH BUTTON ---
  bool touchState = digitalRead(TOUCH_PIN);
  if (touchState && !lastTouchState) { 
    light.setOnOff(!currentPower); 
    Serial.println("[LOCAL] Touch Toggle");
    delay(200); 
  }
  lastTouchState = touchState;

  // --- FADING & LED AUSGABE ---
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 20) {
    lastUpdate = millis();

    float targetVal = currentPower ? (float)currentHsv.v : 0.0f;
    auto approach = [](float &current, float target) {
      float diff = target - current;
      if (abs(diff) < 0.5f) current = target;
      else current += diff / FADE_SPEED;
    };

    approach(fadeR, (float)targetR);
    approach(fadeG, (float)targetG);
    approach(fadeB, (float)targetB);
    approach(fadeBrightness, targetVal);

    for (int i = 0; i < NUM_LEDS; i++) {
      strip.setPixelColor(i, strip.Color((int)fadeR, (int)fadeG, (int)fadeB));
    }
    strip.setBrightness((uint8_t)fadeBrightness);
    strip.show();
  }
}