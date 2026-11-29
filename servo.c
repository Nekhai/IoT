#include <ESP32Servo.h>

Servo myservo;
int pos = 0;
const int servoPin = 13;
const int btnOpenPin = 18;
const int btnClosePin = 19;

void setup() {
    Serial.begin(115200);
    pinMode(btnOpenPin, INPUT_PULLUP);
    pinMode(btnClosePin, INPUT_PULLUP);

    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    myservo.setPeriodHertz(50);           // Standard 50 Hz servo frequency
    myservo.attach(servoPin, 500, 2400);  // Full 0-180 degree pulse range
    myservo.write(pos);                   // Start closed (0 degrees)
}

void loop() {
    // Button 1 pressed -> Open (sweep from current position to 180)
    if (digitalRead(btnOpenPin) == LOW && pos < 180) {
        for (; pos <= 180; pos += 1) {
            myservo.write(pos);
            delay(15);
        }
        pos = 180;
        Serial.println("Door/Window: OPEN");
    }

    // Button 2 pressed -> Close (sweep from current position to 0)
    if (digitalRead(btnClosePin) == LOW && pos > 0) {
        for (; pos >= 0; pos -= 1) {
            myservo.write(pos);
            delay(15);
        }
        pos = 0;
        Serial.println("Door/Window: CLOSED");
    }
}