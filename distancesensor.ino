#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin definitions
const int trigPin = 13;   // Ultrasonic Trigger
const int echoPin = 12;   // Ultrasonic Echo
const int buzzerPin = 26; // Buzzer

const int thresholdDistance = 50; // cm, buzzer triggers if closer

// LCD initialization (I2C address 0x27, 16x2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Ultrasonic Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Distance: --- cm");
}

long getDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
  long distance = duration * 0.034 / 2; // Convert to cm
  return distance;
}

void loop() {
  long distance = getDistanceCM();

  // Display distance on LCD
  lcd.setCursor(10, 1);
  if (distance > 0 && distance < 25) {
    lcd.print(distance);
    lcd.print(" cm ");
  } else {
    lcd.print("--- cm");
  }

  // Buzzer control
  if (distance > 0 && distance <= thresholdDistance) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  // Serial monitor for debugging
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(200); // update every 0.2s
}
