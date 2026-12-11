/*
 * Arduino Road Safety Alert System
 * Sensor: HC-SR04 Ultrasonic Sensor (Trig: Pin 9, Echo: Pin 10)
 * Outputs: Warning LED (Pin 7), 16x2 I2C LCD (Address 0x27)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin connections
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int LED_PIN  = 7;

// Detection settings
const float DETECTION_DISTANCE_CM = 20.0;
const unsigned long ALERT_DURATION_MS = 10000;

bool alertActive = false;
unsigned long alertStartTime = 0;

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 30,000 us timeout (~5 meters max range)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1.0;
  }

  return (duration * 0.0343) / 2.0;
}

void showClearScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Road is Clear");
}

void showAlertScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SLOW DOWN!");
  lcd.setCursor(0, 1);
  lcd.print("Someone on Road");
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Road Safety");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  showClearScreen();
}

void loop() {
  float distance = getDistance();

  Serial.print("Distance: ");
  if (distance < 0) {
    Serial.println("Out of range");
  } else {
    Serial.print(distance, 1);
    Serial.println(" cm");
  }

  // Detect object within threshold
  if (distance > 0 && distance < DETECTION_DISTANCE_CM) {
    alertStartTime = millis(); // Refresh timer while obstacle remains present

    if (!alertActive) {
      alertActive = true;
      digitalWrite(LED_PIN, HIGH);
      showAlertScreen();
    }
  }

  // Clear alert after 10 seconds of no detection
  if (alertActive && (millis() - alertStartTime >= ALERT_DURATION_MS)) {
    alertActive = false;
    digitalWrite(LED_PIN, LOW);
    showClearScreen();
  }

  delay(100);
}
