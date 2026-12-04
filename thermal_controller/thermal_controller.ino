#include <LiquidCrystal.h>
#include <math.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 6);

const int THERM_PIN = A0;
const int FAULT_PIN = 2;   // Isolated input from PC817
const int BUZZER_PIN = 8;
const int FAN_PWM_PIN = 9;

// NTC 10k Thermistor Beta parameters
const float SERIES_R = 10000.0;
const float NOMINAL_R = 10000.0;
const float NOMINAL_T = 298.15; // 25C in Kelvin
const float BETA = 3950.0;

void setup() {
  Serial.begin(9600);
  pinMode(FAULT_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FAN_PWM_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("Thermal Loop");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear();
}

float readTempF() {
  int adc = analogRead(THERM_PIN);
  if (adc <= 0 || adc >= 1023) return 0.0;
  // Thermistor is on high side (5V to A0), 10k resistor on low side (A0 to GND)
  float rTherm = SERIES_R * ((1023.0 / adc) - 1.0);
  float tempK = 1.0 / ((1.0 / NOMINAL_T) + (log(rTherm / NOMINAL_R) / BETA));
  float tempC = tempK - 273.15;
  return (tempC * 9.0 / 5.0) + 32.0;
}

void loop() {
  float tempF = readTempF();
  bool hwFault = (digitalRead(FAULT_PIN) == LOW); // PC817 pulls LOW on trip

  // Proportional fan control (75F = 0%, 95F+ = 100%)
  int pwm = 0;
  if (hwFault) {
    pwm = 255;
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    if (tempF > 75.0) {
      pwm = map(constrain((int)tempF, 75, 95), 75, 95, 90, 255);
    }
  }
  analogWrite(FAN_PWM_PIN, pwm);

  int fanPct = map(pwm, 0, 255, 0, 100);

  // Update LCD
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempF, 1);
  lcd.print("F  Fan:");
  lcd.print(fanPct);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  if (hwFault) {
    lcd.print("STAT: HW TRIP!  ");
  } else {
    lcd.print("STAT: NORMAL    ");
  }

  // Serial telemetry
  Serial.print("Temp_F:");
  Serial.print(tempF, 1);
  Serial.print(",Fan_Pct:");
  Serial.print(fanPct);
  Serial.print(",HW_Fault:");
  Serial.println(hwFault ? 1 : 0);

  delay(250);
}
