// Pin assignments
const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;
const int buzzer = 6;
const int waterSensor = A0;

// LEDs wired pin -> resistor -> LED -> GND, so HIGH = ON
const int LED_ON = HIGH;
const int LED_OFF = LOW;

// Buzzer toggle time per level (ms): index 0 = silent, 1 = slow, 2 = semi fast, 3 = fast
const unsigned long beatInterval[4] = {0, 500, 250, 100};

bool buzzerOn = false;
unsigned long lastBeat = 0;
unsigned long lastPrint = 0;

void setLEDs(bool g, bool y, bool r) {
  digitalWrite(greenLED,  g ? LED_ON : LED_OFF);
  digitalWrite(yellowLED, y ? LED_ON : LED_OFF);
  digitalWrite(redLED,    r ? LED_ON : LED_OFF);
}

void setup() {
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(waterSensor, INPUT);

  Serial.begin(9600);
}

void loop() {
  int waterLevel = analogRead(waterSensor);

  // Work out the level (0-3) and set the LEDs
  int level;
  if (waterLevel > 670) {
    level = 3;
    setLEDs(true, true, true);
  }
  else if (waterLevel > 600) {
    level = 2;
    setLEDs(true, true, false);
  }
  else if (waterLevel > 500) {
    level = 1;
    setLEDs(true, false, false);
  }
  else {
    level = 0;
    setLEDs(false, false, false);
  }

  // Buzzer beat
  if (level == 0) {
    buzzerOn = false;
    digitalWrite(buzzer, LOW);
  }
  else if (millis() - lastBeat >= beatInterval[level]) {
    lastBeat = millis();
    buzzerOn = !buzzerOn;
    digitalWrite(buzzer, buzzerOn ? HIGH : LOW);
  }

  // Print every 500 ms so the Serial Monitor stays readable
  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    Serial.print("Water Level: ");
    Serial.println(waterLevel);
  }
}