// Intruder Alarm - Milestone 1 Wokwi proof of concept
// EGEN5201F - Oscar Oguledo
//
// Switch ON  -> ARMED. Motion while ARMED -> ALARM (buzzer keeps sounding).
// Switch OFF -> DISARMED (stops the alarm). Flip ON again to re-arm.
// The switch position at power-up decides the starting state.

const uint8_t PIN_PIR       = 27;
const uint8_t PIN_SWITCH    = 26;   // INPUT_PULLUP: LOW = ON (flip if your switch is wired the other way)
const uint8_t PIN_BUZZER    = 25;
const uint8_t PIN_LED_RED   = 14;
const uint8_t PIN_LED_GREEN = 13;

enum State { DISARMED, ARMED, ALARM };
const char* NAMES[] = {"DISARMED", "ARMED", "ALARM"};
State state = DISARMED;
uint32_t enteredAt = 0;
int lastTone = 0;

void setState(State s) {
  if (s == state) return;
  Serial.printf("[%8lu ms] %s -> %s\n", (unsigned long)millis(), NAMES[state], NAMES[s]);
  state = s;
  enteredAt = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_SWITCH, INPUT_PULLUP);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);

  state = (digitalRead(PIN_SWITCH) == LOW) ? ARMED : DISARMED;
  Serial.printf("Ready, starting in %s\n", NAMES[state]);
}

void loop() {
  bool switchOn = digitalRead(PIN_SWITCH) == LOW;
  bool motion   = digitalRead(PIN_PIR) == HIGH;

  // State machine
  if (!switchOn)                               setState(DISARMED);  // switch OFF: from any state
  else if (state == DISARMED)                  setState(ARMED);     // switch ON
  else if (state == ARMED && motion)           setState(ALARM);     // motion while armed

  // Outputs
  uint32_t t = millis() - enteredAt;
  digitalWrite(PIN_LED_GREEN, state == DISARMED);
  digitalWrite(PIN_LED_RED, state == ARMED || (state == ALARM && (t % 250) < 125));

  int note = (state == ALARM) ? (((t / 250) & 1) ? 1300 : 900) : 0;   // two-tone siren
  if (note != lastTone) {
    lastTone = note;
    if (note) tone(PIN_BUZZER, note); else noTone(PIN_BUZZER);
  }
}
