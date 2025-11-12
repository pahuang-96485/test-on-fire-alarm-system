#include <LiquidCrystal.h> 
// Library for LCD


float temp; // Variable for temperature value
float volt; // Variable for temperature calculation
float volt1; // Variable for temperature calculation
int led_red = 7; // Pin for luminous alarm
int buzzer = 9; // Pin for alarm sound
int gas = A1; // Pin for Smoke Sensor
int sensorval; // Variable for smoke level
int value = 0; // Variable for user input
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // Pins for LCD

void setup()
{
  lcd.begin(16, 2);  // Set LCD size
  pinMode(led_red, OUTPUT); // Set RGB as output
  pinMode(buzzer, OUTPUT); // Set buzzer as output
  pinMode(gas, INPUT); // Set gas sensor as input
  Serial.begin(9600);
}

void loop() {  
  volt = analogRead(A0);                  // Read analog signal from the temperature sensor (A0)
  volt1 = (volt / 1023) * 5000;           // Convert the analog value (0–1023) to millivolts (0–5000 mV)
  temp = (volt1 - 500) / 10;              // Convert millivolts to temperature in Celsius (sensor-specific)

  sensorval = analogRead(gas);            // Read analog signal from the smoke sensor (A1)

  lcd.setCursor(0, 0);                    // Set cursor to beginning of first LCD row
  lcd.print("Temp: ");                    // Display "Temp: " label
  lcd.setCursor(6, 0);                    // Position cursor after the label
  lcd.print(temp);                        // Display temperature value
  lcd.setCursor(12, 0);                   // Move cursor to near end of first row
  lcd.print("c");                         // Display Celsius symbol

  lcd.setCursor(0, 1);                    // Set cursor to beginning of second row
  lcd.print("Smoke Level: ");            // Display "Smoke Level:" label
  lcd.setCursor(13, 1);                   // Position cursor to display smoke value
  lcd.print(sensorval);                  // Display the smoke sensor reading (0–1023)

  if (sensorval > 700 || temp > 50) {    // If smoke is high OR temperature is above 50°C
    lcd.clear();                         // Clear LCD before displaying alert
    lcd.print("!! FIRE ALERT !!");       // Show fire alert on LCD
    digitalWrite(led_red, HIGH);         // Turn on red LED to indicate alarm
    tone(buzzer, 1000);                  // Turn on buzzer with 1000 Hz tone
    Serial.println("ALERT: Fire Detected!"); // Print fire alert to Serial Monitor
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.print(" C, Smoke Level: ");
    Serial.println(sensorval);
  } else {
    lcd.clear();                         // Clear LCD before showing normal message
    lcd.print("System Normal");          // Display "System Normal"
    digitalWrite(led_red, LOW);          // Turn off red LED
    noTone(buzzer);                      // Stop the buzzer
    Serial.println("System Normal");     // Print normal status to Serial Monitor
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.print(" C, Smoke Level: ");
    Serial.println(sensorval);
  }

  delay(1000);                            // Pause for 1 second before the next reading
}
