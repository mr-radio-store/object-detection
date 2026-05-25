#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Pin Definitions ---
#define TRIG 2
#define ECHO 3
#define REED 4

#define LED_RED    8
#define LED_YELLOW 9
#define LED_GREEN  10

void setup() {
  Serial.begin(9600);

  // --- Initialize OLED ---
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("Starting");
  display.display();
  delay(1000);

  // --- Initialize Pins ---
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(REED, INPUT_PULLUP);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  Serial.println("System Start: Ultrasonic + Reed + OLED");
}

// --- Ultrasonic Distance Function ---
long readUltrasonicDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 60000);
  long distance = duration * 0.034 / 2; // cm
  return distance;
}

void loop() {
  long distance = readUltrasonicDistance();
  const float transmitFreq = 40000.0; // 40 kHz typical

  int reedState = digitalRead(REED);

  // --- Serial Output ---
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Transmit: ");
  Serial.print(transmitFreq / 1000, 1);
  Serial.print(" kHz | ");
  Serial.println(reedState == LOW ? "Magnet Detected" : "No Magnet");

  // --- LED Control ---
  if (distance > 0 && distance < 20) {         // Near
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, LOW);
  } 
  else if (distance >= 20 && distance <= 40) { // Medium
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_GREEN, LOW);
  } 
  else if (distance > 40) {                    // Far
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, HIGH);
  } 
  else {                                       // Invalid
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, LOW);
  }

  // --- OLED Display Update ---
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  // Distance and Frequency on the same line
  display.setCursor(0, 0);
  display.print(distance);
  display.print("cm ");
  display.print(transmitFreq / 1000, 0);
  display.println("kHz");

  // Magnet status on the next line
  display.setCursor(0, 36);
  display.print("Magnet:");
  display.println(reedState == LOW ? "YES" : "NO");

  display.display();

  delay(300);
}
