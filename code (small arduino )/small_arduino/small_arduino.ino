#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Pins
int soilPin = A0;
int fanPin = 3;
int pumpPin = 4;

void setup() {
  pinMode(fanPin, OUTPUT);
  pinMode(pumpPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  dht.begin();
}

void loop() {

  int soilValue = analogRead(soilPin);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // 💧 التحكم في البامب
  if (soilValue > 600) {
    digitalWrite(pumpPin, LOW); // شغال
  } else {
    digitalWrite(pumpPin, HIGH); // فاصل
  }

  // 🌬️ التحكم في المروحة
  if (temp > 30) {
    digitalWrite(fanPin, LOW); // شغال
  } else {
    digitalWrite(fanPin, HIGH); // فاصل
  }

  // 📺 عرض البيانات
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(hum);
  lcd.print(" %");

  lcd.setCursor(0, 2);
  lcd.print("Soil: ");
  lcd.print(soilValue);

  if (soilValue > 600) {
    lcd.setCursor(0, 3);
    lcd.print("Pump: ON ");
  } else {
    lcd.setCursor(0, 3);
    lcd.print("Pump: OFF");
  }

  delay(2000);
}
