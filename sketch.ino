
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ESP32 Input Pins
#define VOLTAGE_PIN 34
#define CURRENT_PIN 35
#define TEMP_PIN 32

// Output Pins
#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27
#define BUZZER 14

// Battery Parameters (Simulation)
float voltage = 0;
float current = 0;
float temperature = 0;

float soc = 0;
float soh = 90.0;

String status = "";
String fault = "";

void setup() {
  Serial.begin(115200);

  // Pin Configuration
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // LCD Initialization
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Battery Monitor");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();

  Serial.println("Smart Battery Management System");
  Serial.println("--------------------------------");
}

void loop() {

  // Read Analog Inputs
  int voltageADC = analogRead(VOLTAGE_PIN);
  int currentADC = analogRead(CURRENT_PIN);
  int tempADC = analogRead(TEMP_PIN);

  // Convert ADC Values
  voltage = (voltageADC / 4095.0) * 16.0;
  current = (currentADC / 4095.0) * 5.0;
  temperature = (tempADC / 4095.0) * 60.0;

  // State of Charge Estimation
  soc = ((voltage - 10.5) / 5.5) * 100.0;
  soc = constrain(soc, 0, 100);

  // Sample State of Health
  float presentCapacity = 4.5;
  float ratedCapacity = 5.0;

  soh = (presentCapacity / ratedCapacity) * 100.0;

  // Fault Detection
  fault = "NONE";

  if (voltage < 10.5) {
    fault = "LOW VOLTAGE";
  }
  else if (temperature >= 50) {
    fault = "HIGH TEMP";
  }
  else if (current >= 4.8) {
    fault = "HIGH CURRENT";
  }

  // Battery Status
  if (voltage < 10.5 ||
      temperature >= 50 ||
      current >= 4.8) {

    status = "CRITICAL";
  }
  else if (voltage < 11.5 ||
           temperature >= 40 ||
           current > 4.5) {

    status = "WARNING";
  }
  else {
    status = "NORMAL";
  }

  // LED and Buzzer Control
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  if (status == "NORMAL") {
    digitalWrite(GREEN_LED, HIGH);
  }
  else if (status == "WARNING") {
    digitalWrite(YELLOW_LED, HIGH);
  }
  else {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  // LCD Display
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 1);
  lcd.print(" I:");
  lcd.print(current, 1);
  lcd.print("A ");

  lcd.setCursor(0, 1);
  lcd.print(status);
  lcd.print(" S:");
  lcd.print((int)soc);
  lcd.print("%   ");

  // Serial Monitor Output
  Serial.println("\n--- Battery Parameters ---");

  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" A");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("State of Charge: ");
  Serial.print(soc);
  Serial.println(" %");

  Serial.print("State of Health: ");
  Serial.print(soh);
  Serial.println(" %");

  Serial.print("Battery Status: ");
  Serial.println(status);

  Serial.print("Fault Detection: ");
  Serial.println(fault);

  Serial.println("--------------------------");

  delay(1000);
}
