// вся лента одним цветом; через ledsShow, чтобы учесть порядок цветов
// (прямой вывод FastLED showColor его обходит: на ленте GRB зелёная вспышка выходила красной, а голубая - фиолетовой)
static void showSolid(CRGB color, uint8_t bri) {
  for (int i = 0; i < strip->size(); i++) leds[i] = color;
  ledsShow(bri);
}

void fader(CRGB color) {
  static uint32_t tmr;
  static int val = 0;
  static bool dir = true;
  if (millis() - tmr >= 20) {
    tmr = millis();
    val += dir ? 3 : -3;
    val = constrain(val, 5, 120);
    if (val >= 120 || val <= 5) dir = !dir;
    showSolid(color, val);
  }
}

void fadeBlink(CRGB color) {
  for (int i = 0; i < 200; i += 20) {
    showSolid(color, i);
    delay(20);
  }
  for (int i = 200; i > 0; i -= 20) {
    showSolid(color, i);
    delay(20);
  }
  strip->clearLedData();
  ledsShow(0);
}
