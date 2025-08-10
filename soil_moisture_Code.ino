// Required for Blynk IoT
#define BLYNK_TEMPLATE_ID "TMPL3HkcQlRWg"
#define BLYNK_TEMPLATE_NAME "Plant irrigation system"
#define BLYNK_AUTH_TOKEN "GQWYA_LA8LyN4b4QFMgn89fTenI7kVNX"

#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#define sensor 33
#define relay 4

LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

// WiFi credentials
char ssid[] = "pathya";
char pass[] = "pathya@1122";

// Moisture reading function
void soilMoisture() {
  int value = analogRead(sensor);
  value = map(value, 0, 4095, 0, 100);
  value = (value - 100) * -1;

  Blynk.virtualWrite(V0, value);
  Serial.print("Moisture: ");
  Serial.println(value);

  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(value);
  lcd.print(" %   "); // Clear trailing chars
}

// Blynk virtual button to control relay
BLYNK_WRITE(V1) {
  bool Relay = param.asInt();
  if (Relay == 1) {
    digitalWrite(relay, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Motor is ON ");
  } else {
    digitalWrite(relay, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Motor is OFF");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(relay, OUTPUT);
  digitalWrite(relay, HIGH);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(1, 0);
  lcd.print("System Loading");
  for (int a = 0; a <= 15; a++) {
    lcd.setCursor(a, 1);
    lcd.print(".");
    delay(100);
  }
  lcd.clear();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);

  // Read moisture every 2 seconds
  timer.setInterval(2000L, soilMoisture);
}

void loop() {
  Blynk.run();
  timer.run();
}
