#define WATER_PIN 4
#define LED_PIN_1 5   // ORANGE
#define LED_PIN_2 21  // GREEN
#define LED_PIN_3 19  // RED
#define BUZZER_PIN 18

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  pinMode(LED_PIN_3, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  int waterValue = analogRead(WATER_PIN);
  Serial.println(waterValue);

  int beepDelay = 500; // default 500ms

  // Decide LED and beep delay based on water level
  if (waterValue >= 2000) {           // GREEN
    digitalWrite(LED_PIN_2, HIGH);
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_3, LOW);
    beepDelay = 100;                   // fast beep
  }
  else if (waterValue >= 1750) {      // ORANGE
    digitalWrite(LED_PIN_1, HIGH);
    digitalWrite(LED_PIN_2, LOW);
    digitalWrite(LED_PIN_3, LOW);
    beepDelay = 300;                   // medium beep
  }
  else if (waterValue >= 1500) {      // RED
    digitalWrite(LED_PIN_3, HIGH);
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);
    beepDelay = 500;                   
  }
  else {                              
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);
    digitalWrite(LED_PIN_3, LOW);
    digitalWrite(BUZZER_PIN, LOW);]]]]]
    delay(200);
    return;                            
  }

  // Beep the buzzer
  digitalWrite(BUZZER_PIN, HIGH);
  delay(beepDelay);
  digitalWrite(BUZZER_PIN, LOW);
  delay(beepDelay);
}
