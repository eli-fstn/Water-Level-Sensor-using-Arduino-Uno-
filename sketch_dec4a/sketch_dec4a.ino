#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin assignments
const int buzzer = 6;
const int waterSensor = A0;

// Buzzer intervals (milliseconds)
const unsigned long beatInterval[4] = {
  0, 500, 250, 100
};

bool buzzerOn = false;
unsigned long lastBeat = 0;
unsigned long lastPrint = 0;

int previousLevel = -1;

// Display warning messages
void displayWarning(int level) {
  lcd.clear();

  switch (level) {
    case 0:
      lcd.setCursor(0, 0);
      lcd.print("WATER LEVEL:");
      lcd.setCursor(0, 1);
      lcd.print("Normal condition");
      break;

    case 1:
      lcd.setCursor(0, 0);
      lcd.print("LOW WARNING");
      lcd.setCursor(0, 1);
      lcd.print("Water rising");
      break;

    case 2:
      lcd.setCursor(0, 0);
      lcd.print("HIGH WARNING");
      lcd.setCursor(0, 1);
      lcd.print("Flood risk!");
      break;

    case 3:
      lcd.setCursor(0, 0);
      lcd.print("DANGER!");
      lcd.setCursor(0, 1);
      lcd.print("Critical level!");
      break;
  }
}

void setup() {
  // Initialize buzzer
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Initialize water sensor
  pinMode(waterSensor, INPUT);

  // Initialize Serial Monitor
  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("Water Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
}

void loop() {
  int waterLevel = analogRead(waterSensor);

  // Determine water level
  int level;

  if (waterLevel > 600) {
    level = 3;
  }
  else if (waterLevel > 520) {
    level = 2;
  }
  else if (waterLevel > 400) {
    level = 1;
  }
  else {
    level = 0;
  }

  // Update LCD only when the warning level changes
  if (level != previousLevel) {
    displayWarning(level);

    // Reset buzzer when warning level changes
    buzzerOn = false;
    digitalWrite(buzzer, LOW);
    lastBeat = millis();

    previousLevel = level;
  }

  // Buzzer control
  if (level == 0) {
    buzzerOn = false;
    digitalWrite(buzzer, LOW);
  }
  else if (millis() - lastBeat >= beatInterval[level]) {
    lastBeat = millis();
    buzzerOn = !buzzerOn;

    digitalWrite(buzzer, buzzerOn ? HIGH : LOW);
  }

  // Serial Monitor readings every 500ms
  if (millis() - lastPrint >= 500) {
    lastPrint = millis();

    Serial.print("Water Level: ");
    Serial.print(waterLevel);
    Serial.print(" | Warning Level: ");
    Serial.println(level);
  }
}
