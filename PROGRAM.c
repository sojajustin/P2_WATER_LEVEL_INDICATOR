#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x26, 16, 2);

#define TRIG 9
#define ECHO 10

#define LED_LOW 2
#define LED_MID 3
#define LED_HIGH 4

#define MOTOR 5

long duration;
float distance;

float tankHeight = 350.0;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(LED_LOW, OUTPUT);
  pinMode(LED_MID, OUTPUT);
  pinMode(LED_HIGH, OUTPUT);

  pinMode(MOTOR, OUTPUT);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("Water Level Sys");
  delay(2000);
  lcd.clear();
}

void loop() {

  // Ultrasonic trigger
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Read echo
  duration = pulseIn(ECHO, HIGH);

  // Distance (cm)
  distance = duration * 0.034 / 2;

  // Level calculation
  float level = tankHeight - distance;

  if (level < 0) level = 0;
  if (level > tankHeight) level = tankHeight;

  int percent = (level / tankHeight) * 100;

  // ================= LCD =================
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(percent);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm   ");

  // ================= SERIAL =================
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Level: ");
  Serial.print(percent);
  Serial.println(" %");

  // ================= LOGIC =================
  if (percent < 30) {
    digitalWrite(LED_LOW, HIGH);
    digitalWrite(LED_MID, LOW);
    digitalWrite(LED_HIGH, LOW);
    digitalWrite(MOTOR, HIGH);
  }
  else if (percent < 70) {
    digitalWrite(LED_LOW, LOW);
    digitalWrite(LED_MID, HIGH);
    digitalWrite(LED_HIGH, LOW);
    digitalWrite(MOTOR, HIGH);
  }
  else {
    digitalWrite(LED_LOW, LOW);
    digitalWrite(LED_MID, LOW);
    digitalWrite(LED_HIGH, HIGH);
    digitalWrite(MOTOR, LOW);
  }

  delay(500);
}
