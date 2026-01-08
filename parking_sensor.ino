#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int echo = 8;
const int trigger = 9;
const int Mled = 10;
const int Sled = 11;
const int Kled = 6;
const int buzzer = 13;

long zaman;
int mesafe;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(echo, INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(Mled, OUTPUT);
  pinMode(Sled, OUTPUT);
  pinMode(Kled, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {

  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  zaman = pulseIn(echo, HIGH);
  mesafe = (zaman / 2) / 29.1;

  Serial.println(mesafe);

  lcd.clear();
  lcd.setCursor(0, 0);

  if (mesafe < 5) {
    lcd.print("STOP STOP STOPPP");
  } else {
    lcd.print("Distance: ");
    lcd.print(mesafe);
    lcd.print(" cm");
  }

  digitalWrite(Mled, LOW);
  digitalWrite(Sled, LOW);
  digitalWrite(Kled, LOW);
  digitalWrite(buzzer, LOW);

  if (mesafe <= 5) {
    digitalWrite(Kled, HIGH);
    digitalWrite(buzzer, HIGH);
  }
  else if (mesafe <= 10) {
    digitalWrite(Kled, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(Kled, LOW);
    digitalWrite(buzzer, LOW);
    delay(250);
  }
  else if (mesafe <= 35) {
    digitalWrite(Sled, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(Sled, LOW);
    digitalWrite(buzzer, LOW);
    delay(450);
  }
  else if (mesafe <= 60) {
    digitalWrite(Mled, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(Mled, LOW);
    digitalWrite(buzzer, LOW);
    delay(1100);
  }
}
