#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C mylcd(0x27, 16, 2);
#define DHTPIN 17
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);
    mylcd.init();
    mylcd.backlight();
    mylcd.clear();
    dht.begin();
}

void loop() {
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (!isnan(temperature) && !isnan(humidity)) {
        mylcd.setCursor(0, 0);
        mylcd.print("Temp: ");
        mylcd.print((int)temperature);
        mylcd.print(" C   ");

        mylcd.setCursor(0, 1);
        mylcd.print("Hum: ");
        mylcd.print((int)humidity);
        mylcd.print(" %RH ");
    } else {
        mylcd.setCursor(0, 0);
        mylcd.print("ESP32 Error     ");
        mylcd.setCursor(0, 1);
        mylcd.print("Check DHT11 Pin ");
    }

    delay(2000); // Stable 2-second interval for DHT11
}