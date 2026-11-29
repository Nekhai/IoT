#define fanInPlus 25    // IN+ -> IO25 (S)
#define fanInMinus 26   // IN- -> IO26 (S)

#define btnPowerPin 18  // Button 1: Power ON / OFF
#define btnSpeedPin 19  // Button 2: Cycle through 3 speeds

bool fanOn = false;
int speedLevel = 1; // 1 = Low, 2 = Medium, 3 = High
const int pwmSpeeds[4] = {0, 130, 190, 255}; // PWM values for speeds 1, 2, and 3

bool lastPowerState = HIGH;
bool lastSpeedState = HIGH;

void updateFan() {
    digitalWrite(fanInMinus, LOW);
    if (!fanOn) {
        analogWrite(fanInPlus, 0);
        Serial.println("Fan: OFF");
    } else {
        analogWrite(fanInPlus, pwmSpeeds[speedLevel]);
        Serial.print("Fan: ON | Speed Level: ");
        Serial.println(speedLevel);
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(fanInPlus, OUTPUT);
    pinMode(fanInMinus, OUTPUT);
    pinMode(btnPowerPin, INPUT_PULLUP);
    pinMode(btnSpeedPin, INPUT_PULLUP);

    updateFan();
}

void loop() {
    bool currentPowerState = digitalRead(btnPowerPin);
    bool currentSpeedState = digitalRead(btnSpeedPin);

    // Button 1 (IO18): toggle fan ON or OFF
    if (lastPowerState == HIGH && currentPowerState == LOW) {
        fanOn = !fanOn;
        updateFan();
        delay(200);
    }

    // Button 2 (IO19): cycle through 3 speed levels (1 -> 2 -> 3 -> 1)
    if (lastSpeedState == HIGH && currentSpeedState == LOW) {
        speedLevel++;
        if (speedLevel > 3) {
            speedLevel = 1;
        }
        if (fanOn) {
            updateFan();
        } else {
            Serial.print("Selected Speed Level (fan currently OFF): ");
            Serial.println(speedLevel);
        }
        delay(200);
    }

    lastPowerState = currentPowerState;
    lastSpeedState = currentSpeedState;
}