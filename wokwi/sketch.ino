// Intruder Alarm - Milestone 1 Wokwi proof of concept
// EGEN5201F - Oscar Oguledo

const uint8_t PIN_PIR       = 27;
const uint8_t PIN_SWITCH    = 26;   // INPUT_PULLUP: LOW = ON (flip if your switch is wired the other way)
const uint8_t PIN_BUZZER    = 25;
const uint8_t PIN_LED_RED   = 14;
const uint8_t PIN_LED_GREEN = 13;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_SWITCH, INPUT_PULLUP);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);

  Serial.println("Ready");
}

void loop() {
  bool switchOn = digitalRead(PIN_SWITCH) == LOW;
  bool motion   = digitalRead(PIN_PIR) == HIGH;

  Serial.printf("switch=%d motion=%d\n", switchOn, motion);
  delay(200);
}
