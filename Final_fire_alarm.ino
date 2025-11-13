#include <LiquidCrystal.h>
 
// ---------- Pins ----------
const int LCD_RS = 12, LCD_E = 11, LCD_D4 = 5, LCD_D5 = 4, LCD_D6 = 3, LCD_D7 = 2;
LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
 
const int PIN_LED    = 7;   // visual alarm
const int PIN_BUZZER = 9;   // passive piezo
const int PIN_TEMP   = A0;  // TMP36 by default
const int PIN_GAS    = A1;  // MQ-2 or similar
 
// ---------- Config ----------
const float VREF_mV = 5000.0;  // Uno 5V
const int   ADC_MAX = 1023;
 
const float TEMP_THRESHOLD_C = 50.0; // Patricia’s spec
const int   SMOKE_THRESHOLD  = 700;
 
const float TEMP_HYST  = 2.0;  // hysteresis to avoid chatter
const int   SMOKE_HYST = 30;
 
const uint8_t AVG_SAMPLES = 8; // small smoothing
 
const unsigned long BLINK_MS = 400; // LED blink
const unsigned long BEEP_MS  = 400; // buzzer flip
 
// ---------- State ----------
bool alarmActive = false;
bool ledOn = false;
 
unsigned long tBlink = 0;
unsigned long tBeep  = 0;
unsigned long tPrint = 0;
 
// ---------- Helpers ----------
float readTempC() {
  // TMP36: 10 mV/°C, 500 mV @ 0°C
  long sum = 0;
  for (uint8_t i=0; i<AVG_SAMPLES; i++) { sum += analogRead(PIN_TEMP); delay(2); }
  float adc = sum / (float)AVG_SAMPLES;
  float mV  = (adc / ADC_MAX) * VREF_mV;
  return (mV - 500.0f) / 10.0f;         // <-- If LM35, use: return mV / 10.0f;
}
 
int readSmoke() {
  long sum = 0;
  for (uint8_t i=0; i<AVG_SAMPLES; i++) { sum += analogRead(PIN_GAS); delay(2); }
  return (int)(sum / AVG_SAMPLES);
}
 
void showNormal(float tempC, int smoke) {
  lcd.setCursor(0,0); lcd.print("Temp: ");
  lcd.print("     ");          // clear old digits
  lcd.setCursor(6,0); lcd.print(tempC,1);
  lcd.setCursor(11,0); lcd.print("C ");
 
  lcd.setCursor(0,1); lcd.print("Smoke:");
  lcd.setCursor(7,1); lcd.print("     ");
  lcd.setCursor(7,1); lcd.print(smoke);
}
 
void showAlert() {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("!!! FIRE ALERT !!!");
  lcd.setCursor(0,1); lcd.print("Evacuate/Safety");
}
 
void stopOutputs() {
  noTone(PIN_BUZZER);
  digitalWrite(PIN_LED, LOW);
  ledOn = false;
}
 
// ---------- Setup/Loop ----------
void setup() {
  lcd.begin(16,2);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_TEMP, INPUT);
  pinMode(PIN_GAS, INPUT);
  Serial.begin(9600);
 
  lcd.setCursor(0,0); lcd.print("Fire Alarm Ready");
  lcd.setCursor(0,1); lcd.print("Monitoring...");
  delay(900);
  lcd.clear();
}
 
void loop() {
  float tempC = readTempC();
  int   smoke = readSmoke();
 
  // Hysteresis-aware thresholding
  bool overTemp  = alarmActive ? (tempC > (TEMP_THRESHOLD_C - TEMP_HYST))
                               : (tempC >= TEMP_THRESHOLD_C);
  bool overSmoke = alarmActive ? (smoke > (SMOKE_THRESHOLD - SMOKE_HYST))
                               : (smoke >= SMOKE_THRESHOLD);
 
  if (!alarmActive && (overTemp || overSmoke)) {
    alarmActive = true;
    showAlert();  // immediate alert (no Serial input)
  } else if (alarmActive && !(overTemp || overSmoke)) {
    alarmActive = false;
    stopOutputs();
    lcd.clear();
  }
 
  if (alarmActive) {
    unsigned long now = millis();
 
    // LED blink (non-blocking)
    if (now - tBlink >= BLINK_MS) {
      ledOn = !ledOn;
      digitalWrite(PIN_LED, ledOn ? HIGH : LOW);
      tBlink = now;
    }
 
    // Buzzer: alternate tones for attention
    if (now - tBeep >= BEEP_MS) {
      static bool flip = false; flip = !flip;
      tone(PIN_BUZZER, flip ? 880 : 660, BEEP_MS - 20);
      tBeep = now;
    }
    // Keep alert text visible
 
  } else {
    showNormal(tempC, smoke);
  }
 
  // Optional Serial telemetry for Tinkercad Serial Monitor
  unsigned long now = millis();
  if (now - tPrint >= 500) {
    tPrint = now;
    Serial.print("TempC="); Serial.print(tempC,1);
    Serial.print("\tSmoke="); Serial.print(smoke);
    Serial.print("\tAlarm="); Serial.println(alarmActive ? "ON" : "OFF");
  }
 
  delay(1000); // gentle pacing; logic remains non-blocking
}

