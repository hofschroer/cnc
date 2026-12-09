/*
 * CNC-Pendant fuer GRBL-Plotter ("DIY Steuerung") - Arduino Nano/Uno
 * CNC pendant for GRBL-Plotter ("DIY control")
 *
 * Eigener Arduino mit eigenem USB-Anschluss am PC, 115200 Baud.
 * Separate Arduino on its own USB port, 115200 baud.
 */
const byte PIN_ENC_A  = 2;            // Encoder CLK (Interrupt)
const byte PIN_ENC_B  = 3;            // Encoder DT
const byte PIN_AXIS   = 4;            // Achse waehlen / select axis
const byte PIN_STEP   = 5;            // Schrittweite / step size
const byte PIN_ZERO   = 6;            // 1 s halten: Achse nullen / hold 1 s: zero axis
const byte PIN_CANCEL = 7;            // Jog abbrechen / cancel jog
const byte PIN_LED[3] = {9, 10, 11};  // LEDs X, Y, Z

const char  AXIS[3] = {'X', 'Y', 'Z'};
const float STEP[3] = {0.01, 0.1, 1.0};  // mm pro Raste / mm per detent
const int   FEED[3] = {500, 500, 300};   // mm/min, <= $110..$112

byte axis = 0, stepIndex = 1;
volatile int ticks = 0;
unsigned long lastSend = 0;

struct Button { byte pin; bool stable; bool last; unsigned long changed; };
Button bAxis   = {PIN_AXIS,   HIGH, HIGH, 0};
Button bStep   = {PIN_STEP,   HIGH, HIGH, 0};
Button bZero   = {PIN_ZERO,   HIGH, HIGH, 0};
Button bCancel = {PIN_CANCEL, HIGH, HIGH, 0};
bool zeroSent = false;

void onEncoder() {
  ticks += (digitalRead(PIN_ENC_B) == HIGH) ? 1 : -1;
}

// true genau beim entprellten Druecken / true once per debounced press
bool pressed(Button &b) {
  bool now = digitalRead(b.pin);
  if (now != b.last) { b.last = now; b.changed = millis(); }
  if (millis() - b.changed > 25 && now != b.stable) {
    b.stable = now;
    return now == LOW;
  }
  return false;
}

void showAxis() {
  for (byte i = 0; i < 3; i++) digitalWrite(PIN_LED[i], i == axis);
}

void setup() {
  Serial.begin(115200);
  const byte inputs[] = {PIN_ENC_A, PIN_ENC_B, PIN_AXIS, PIN_STEP, PIN_ZERO, PIN_CANCEL};
  for (byte pin : inputs) pinMode(pin, INPUT_PULLUP);
  for (byte pin : PIN_LED) pinMode(pin, OUTPUT);
  showAxis();
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), onEncoder, FALLING);
}

void loop() {
  while (Serial.available()) Serial.read();  // Rueckmeldungen verwerfen / discard feedback

  if (pressed(bAxis)) { axis = (axis + 1) % 3; showAxis(); noInterrupts(); ticks = 0; interrupts(); }
  if (pressed(bStep)) stepIndex = (stepIndex + 1) % 3;

  if (pressed(bCancel)) {
    Serial.write((uint8_t)0x85);             // GRBL jog cancel
    noInterrupts(); ticks = 0; interrupts();
  }

  pressed(bZero);
  if (bZero.stable == LOW && !zeroSent && millis() - bZero.changed > 1000) {
    Serial.print(F("G10 L20 P0 "));          // Werkstueck-Nullpunkt / work zero
    Serial.print(AXIS[axis]);
    Serial.println('0');
    zeroSent = true;
  }
  if (bZero.stable == HIGH) zeroSent = false;

  if (millis() - lastSend >= 100) {
    noInterrupts();
    int n = ticks;
    ticks = 0;
    interrupts();
    if (n != 0) {
      n = constrain(n, -5, 5);               // Nachlauf begrenzen / limit overrun
      Serial.print(F("$J=G91 G21 "));
      Serial.print(AXIS[axis]);
      Serial.print(n * STEP[stepIndex], 3);
      Serial.print(F(" F"));
      Serial.println(FEED[axis]);
      lastSend = millis();
    }
  }
}
