#include <WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ---------------- WIFI DETAILS ----------------
const char* ssid = "NP";
const char* password = "np61282006";

// ---------------- THINGSPEAK ----------------
unsigned long channelID = 3260679;
const char* writeAPIKey = "URM6ME08ZN71XMR9";

// ---------------- DHT SETTINGS ----------------
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---------------- PINS ----------------
#define RAIN_PIN 34
#define LDR_PIN 35

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- WIFI CLIENT ----------------
WiFiClient client;

void setup() {
  Serial.begin(115200);

  dht.begin();
  lcd.init();
  lcd.backlight();

  WiFi.begin(ssid, password);
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(2000);
  lcd.clear();

  ThingSpeak.begin(client);
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int rainValue = analogRead(RAIN_PIN);
  int ldrValue = analogRead(LDR_PIN);

  // -------- LCD DISPLAY --------
  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C ");

  lcd.print("H:");
  lcd.print(humidity);

  lcd.setCursor(0,1);
  lcd.print("R:");
  lcd.print(rainValue);
  lcd.print(" L:");
  lcd.print(ldrValue);

  // -------- THINGSPEAK --------
  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, humidity);
  ThingSpeak.setField(3, rainValue);
  ThingSpeak.setField(4, ldrValue);

  int x = ThingSpeak.writeFields(channelID, writeAPIKey);

  if(x == 200){
    Serial.println("Data sent to ThingSpeak");
  }
  else{
    Serial.println("Error sending data");
  }

  delay(20000); // ThingSpeak requires 15 sec minimum delay
}
