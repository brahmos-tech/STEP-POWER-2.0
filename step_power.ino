
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pin connections
const int IR_SENSOR = 2;
const int VOLTAGE_PIN = A0;
const int LED_PIN = 13;

// Voltage measurement settings
const float REFERENCE_VOLTAGE = 5.0;
const float VOLTAGE_DIVIDER_RATIO = 1.0;
// Change this ratio if you use a voltage divider.

int footstepCount = 0;
int previousSensorState = HIGH;

void setup()
{
  pinMode(IR_SENSOR, INPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED not found!");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 10);
  display.println("STEP POWER 2.0");
  display.println("System Starting...");
  display.display();

  delay(2000);
}

void loop()
{
  int sensorState = digitalRead(IR_SENSOR);

  // Detect a new footstep
  if (sensorState == LOW && previousSensorState == HIGH)
  {
    footstepCount++;
    digitalWrite(LED_PIN, HIGH);
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
  }

  previousSensorState = sensorState;

  // Read voltage
  int sensorValue = analogRead(VOLTAGE_PIN);

  float voltage = sensorValue * (REFERENCE_VOLTAGE / 1023.0);
  voltage = voltage * VOLTAGE_DIVIDER_RATIO;

  // Display information
  display.clearDisplay();

  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("STEP POWER 2.0");

  display.println("----------------");

  display.print("Footsteps: ");
  display.println(footstepCount);

  display.print("Voltage: ");
  display.print(voltage, 2);
  display.println(" V");

  display.println("----------------");

  display.println("Energy Harvesting");

  display.display();

  Serial.print("Footsteps: ");
  Serial.print(footstepCount);

  Serial.print(" | Voltage: ");
  Serial.println(voltage);

  delay(100);
}
