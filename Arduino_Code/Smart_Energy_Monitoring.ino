#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


// Forward declarations
float readAverageVoltage(uint8_t pin, uint8_t samples);
bool pressed(uint8_t pin);
void setRelays();
void updateIndicators();
void sampleElectricalValues();
void updateDisplay();
void printSerialStatus();

const uint8_t VOLTAGE_PIN = A0;
const uint8_t CURRENT_PIN = A1;
const uint8_t THRESHOLD_PIN = A2;
const uint8_t RELAY_FAN_PIN = 8;
const uint8_t RELAY_LED_PIN = 9;
const uint8_t BUZZER_PIN = 10;
const uint8_t GREEN_LED_PIN = 2;
const uint8_t YELLOW_LED_PIN = 3;
const uint8_t RED_LED_PIN = 4;
const uint8_t FAN_BUTTON_PIN = 5;
const uint8_t LED_BUTTON_PIN = 6;
const uint8_t RESET_BUTTON_PIN = 7;

const bool RELAY_ON = LOW;   // Common 5 V relay modules are active LOW.
const bool RELAY_OFF = HIGH;
const float ADC_REFERENCE_V = 5.0f;
const float ADC_COUNTS = 1023.0f;
const float VOLTAGE_SENSOR_RATIO = 5.0f; // Calibrate this value with a multimeter.
const float ACS712_SENSITIVITY = 0.185f; // V/A for the ACS712-05B (5 A) module.

LiquidCrystal_I2C lcd(0x27, 16, 2);

float currentZeroVoltage = 2.5f;
float energyWh = 0.0f;
float voltageV = 0.0f;
float currentA = 0.0f;
float powerW = 0.0f;
float thresholdW = 15.0f;
bool fanRequested = false;
bool ledRequested = false;
bool overloadLatched = false;

unsigned long lastEnergyMs = 0;
unsigned long lastSampleMs = 0;
unsigned long lastDisplayMs = 0;
unsigned long lastSerialMs = 0;
unsigned long lastButtonMs = 0;

float readAverageVoltage(uint8_t pin, uint8_t samples) {
  unsigned long total = 0;
  for (uint8_t i = 0; i < samples; i++) {
    total += analogRead(pin);
  }
  return (total / (float)samples) * ADC_REFERENCE_V / ADC_COUNTS;
}

bool pressed(uint8_t pin) {
  if (digitalRead(pin) != LOW || millis() - lastButtonMs < 180) return false;
  lastButtonMs = millis();
  return true;
}

void setRelays() {
  bool fanOn = fanRequested;
  bool ledOn = ledRequested && !overloadLatched;
  digitalWrite(RELAY_FAN_PIN, fanOn ? RELAY_ON : RELAY_OFF);
  digitalWrite(RELAY_LED_PIN, ledOn ? RELAY_ON : RELAY_OFF);
}

void updateIndicators() {
  bool warning = !overloadLatched && powerW > thresholdW * 0.80f;
  digitalWrite(GREEN_LED_PIN, (!warning && !overloadLatched) ? HIGH : LOW);
  digitalWrite(YELLOW_LED_PIN, warning ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, overloadLatched ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, overloadLatched ? HIGH : LOW);
}

void sampleElectricalValues() {
  float rawVoltage = readAverageVoltage(VOLTAGE_PIN, 20);
  float rawCurrent = readAverageVoltage(CURRENT_PIN, 40);

  voltageV = rawVoltage * VOLTAGE_SENSOR_RATIO;
  currentA = (rawCurrent - currentZeroVoltage) / ACS712_SENSITIVITY;
  if (currentA < 0.03f) currentA = 0.0f;
  powerW = voltageV * currentA;

  int knob = analogRead(THRESHOLD_PIN);
  thresholdW = 0.0f + (knob / 1023.0f) * 25.0f;   //5.0f

  unsigned long now = millis();
  if (lastEnergyMs != 0) {
    energyWh += powerW * (now - lastEnergyMs) / 3600000.0f;
  }
  lastEnergyMs = now;

  if (powerW > thresholdW && ledRequested) {
    overloadLatched = true; // Lower-priority LED load stays disconnected until reset.
  }
  setRelays();
  updateIndicators();
}

void updateDisplay() {
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltageV, 1);
  lcd.print(" I:");
  lcd.print(currentA, 2);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  if (overloadLatched) {
    lcd.print("OVERLOAD LED OFF");
  } else {
    lcd.print("P:");
    lcd.print(powerW, 1);
    lcd.print(" T:");
    lcd.print(thresholdW, 1);
    lcd.print(" ");
  }
}

void printSerialStatus() {
  Serial.print("Voltage: "); Serial.print(voltageV, 2);
  Serial.print(" V | Current: "); Serial.print(currentA, 3);
  Serial.print(" A | Power: "); Serial.print(powerW, 2);
  Serial.print(" W | Energy: "); Serial.print(energyWh, 3);
  Serial.print(" Wh | Limit: "); Serial.print(thresholdW, 2);
  Serial.print(" W | Fan: "); Serial.print(fanRequested ? "ON" : "OFF");
  Serial.print(" | LED load: ");
  Serial.println((ledRequested && !overloadLatched) ? "ON" : "OFF");
}

void setup() {
  pinMode(RELAY_FAN_PIN, OUTPUT);
  pinMode(RELAY_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(FAN_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUTTON_PIN, INPUT_PULLUP);
  pinMode(RESET_BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RELAY_FAN_PIN, RELAY_OFF);
  digitalWrite(RELAY_LED_PIN, RELAY_OFF);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Energy Manager");
  lcd.setCursor(0, 1);
  lcd.print("Zeroing current");

  delay(1000); // Keep 12 V loads off while the ACS712 zero point is measured.
  currentZeroVoltage = readAverageVoltage(CURRENT_PIN, 100);
  lastEnergyMs = millis();
  lcd.clear();
  lcd.print("Ready: buttons");
  lcd.setCursor(0, 1);
  lcd.print("Fan / LED / Reset");
  delay(1000);
}

void loop() {
  if (pressed(FAN_BUTTON_PIN)) {
    fanRequested = !fanRequested;
    setRelays();
  }
  if (pressed(LED_BUTTON_PIN)) {
    if (!overloadLatched) ledRequested = !ledRequested;
  }
  if (pressed(RESET_BUTTON_PIN)) {
    overloadLatched = false;
  }

  unsigned long now = millis();
  if (now - lastSampleMs >= 250) {
    lastSampleMs = now;
    sampleElectricalValues();
  }
  if (now - lastDisplayMs >= 500) {
    lastDisplayMs = now;
    updateDisplay();
  }
  if (now - lastSerialMs >= 1000) {
    lastSerialMs = now;
    printSerialStatus();
  }
}
