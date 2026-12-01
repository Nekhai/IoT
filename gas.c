#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C mylcd(0x27, 16, 2);

#define gasPin 23
int lastState = -1;

void setup() {
    Serial.begin(115200);

    mylcd.init();
    mylcd.backlight();
    mylcd.setCursor(0, 0);
    mylcd.print("MQ-2 Gas Sensor");
    delay(5000);
    mylcd.clear();

    pinMode(gasPin, INPUT);
}

void loop() {
    boolean gasVal = digitalRead(gasPin);
    Serial.print("Gas status: ");
    Serial.println(gasVal);

    if (gasVal != lastState) {
        mylcd.clear();
        mylcd.setCursor(0, 0);
        if (gasVal == 0) {
            mylcd.print("DANGEROUS!");
        } else {
            mylcd.print("Safety");
        }
        lastState = gasVal;
    }
}