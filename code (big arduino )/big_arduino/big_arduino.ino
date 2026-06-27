//big arduino 
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Sensors
int ldrPin = A3;
int soilPin = A1;

// Relays
int lightRelay = 3;
int pumpRelay = 4;
int fanRelay = 5;

// Ultrasonic
int trigPin = 11;
int echoPin = 10;

// Buzzer
int buzzer = 12;

long duration;
float distance;

void setup() {
  pinMode(lightRelay, OUTPUT);
  pinMode(pumpRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.init();
  lcd.backlight();

  dht.begin();
}

float getWaterLevel() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  return distance;
}

void loop() {

  int ldrValue = analogRead(ldrPin);
  int soilValue = analogRead(soilPin);

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  float waterLevel = getWaterLevel();

  // 🌞 التحكم في الإضاءة
  if (ldrValue < 500) {
    digitalWrite(lightRelay, LOW);
  } else {
    digitalWrite(lightRelay, HIGH);
  }

  // 💧 التحكم في الري
  if (soilValue > 600) {
    digitalWrite(pumpRelay, LOW);
  } else {
    digitalWrite(pumpRelay, HIGH);
  }

  // 🌬️ التحكم في المروحة
  if (temp > 30) {
    digitalWrite(fanRelay, LOW);
  } else {
    digitalWrite(fanRelay, HIGH);
  }

  // 🚨 مستوى الخزان
  lcd.clear();

  if (waterLevel >= 13) { // الخزان فاضي (15 - 2)
    digitalWrite(buzzer, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Tank Empty !!");

    lcd.setCursor(0, 1);
    lcd.print("Y&M");

  } else {
    digitalWrite(buzzer, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temp);
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(hum);
    lcd.print("%");

    lcd.setCursor(0, 2);
    lcd.print("Soil: ");
    lcd.print(soilValue);

    lcd.setCursor(0, 3);
    lcd.print("Water: ");
    lcd.print(15 - waterLevel);
    lcd.print("cm");
  }

  delay(2000);
}
