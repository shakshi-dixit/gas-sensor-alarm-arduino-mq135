#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int SENSOR_PIN = A0;
const int BUZZER_PIN = 8;

const int HIGH_THRESHOLD = 450;  // set after bench testing
const int LOW_THRESHOLD  = 400;  // must be smaller than HIGH

bool buzzerOn = false;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.print("MQ-135 warming");
  delay(20000);  // sensor warm-up
  lcd.clear();
}

void loop() {
  int raw = analogRead(SENSOR_PIN);   // acquire

  if (raw <= 0 || raw >= 1023) {      // validate
    lcd.clear();
    lcd.print("Sensor fault");
    Serial.println("FAULT,invalid sample");
    digitalWrite(BUZZER_PIN, LOW);
    buzzerOn = false;
    delay(1000);
    return;
  }

  lcd.setCursor(0, 0);                // display
  lcd.print("Gas: ");
  lcd.print(raw);
  lcd.print("    ");

  if (raw >= HIGH_THRESHOLD) {        // decide
    buzzerOn = true;
  } else if (raw <= LOW_THRESHOLD) {
    buzzerOn = false;
  }                                   // between limits: keep state

  digitalWrite(BUZZER_PIN, buzzerOn ? HIGH : LOW);

  lcd.setCursor(0, 1);
  lcd.print(buzzerOn ? "Alarm: ON    " : "Alarm: OFF   ");

  Serial.print("raw=");
  Serial.print(raw);
  Serial.print(",buzzer=");
  Serial.println(buzzerOn);

  delay(500);
}
