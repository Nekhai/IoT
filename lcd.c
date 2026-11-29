#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int button1Pin = 18;
const int button2Pin = 19;

void setup() {
    pinMode(button1Pin, INPUT_PULLUP);
    pinMode(button2Pin, INPUT_PULLUP);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("ESP32 Ready");
    lcd.setCursor(0, 1);
    lcd.print("Press a button..");
}

void loop() {
    bool btn1Pressed = (digitalRead(button1Pin) == LOW);
    bool btn2Pressed = (digitalRead(button2Pin) == LOW);

    if (btn1Pressed && btn2Pressed) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Both Pressed!");
        lcd.setCursor(0, 1);
        lcd.print("System Alert");
        delay(250);
    }
    else if (btn1Pressed) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Button 1 Active");
        lcd.setCursor(0, 1);
        lcd.print("Lights: ON");
        delay(250);
    }
    else if (btn2Pressed) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Button 2 Active");
        lcd.setCursor(0, 1);
        lcd.print("Water: ON");
        delay(250);
    }
}