#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin connections
const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 7;

// Detection settings
const int detectionDistance = 20;
const unsigned long alertDuration = 10000;

bool alertActive = false;
unsigned long alertStartTime = 0;

float getDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
    return -1;

  float distance = duration * 0.0343 / 2;

  return distance;
}

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(ledPin, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Road Safety");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();

  Serial.begin(9600);
}

void loop()
{
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  // Detect object within 20 cm
  if (distance > 0 && distance < detectionDistance)
  {
    if (!alertActive)
    {
      alertActive = true;
      alertStartTime = millis();

      digitalWrite(ledPin, HIGH);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("SLOW DOWN!");
      lcd.setCursor(0, 1);
      lcd.print("Someone on Road");
    }
  }

  // Keep alert active for 10 seconds
  if (alertActive)
  {
    if (millis() - alertStartTime >= alertDuration)
    {
      alertActive = false;

      digitalWrite(ledPin, LOW);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Road is Clear");
    }
  }

  delay(100);
}
