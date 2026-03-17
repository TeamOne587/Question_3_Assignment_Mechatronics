#include <Servo.h>
#include <LiquidCrystal.h>

Servo myServo;

const int potPin = A0;
const int servoPin = 9;
const int buttonPin = 2;
const int rs = 12, en = 11, d4 = 6, d5 = 5, d6 = 4, d7 = 3;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

bool autoMode = false;   // start manual
bool lastButton = HIGH;

int autoAngle = 0;
int autoDirection = 1;

void setup() {
  myServo.attach(servoPin);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  lcd.begin(16, 2);
}

void loop() {

  int reading = digitalRead(buttonPin);

  // Detect button press (HIGH -> LOW)
  if (reading == LOW && lastButton == HIGH) {
    autoMode = !autoMode;
    Serial.print("Auto Mode: ");
    Serial.println(autoMode ? "ON" : "OFF");
    delay(200);  // simple debounce
  }

  lastButton = reading;

  if (autoMode) {
    // Auto movement
    autoAngle += autoDirection;
    if (autoAngle >= 180) autoDirection = -1;
    if (autoAngle <= 0)   autoDirection = 1;
    lcd.clear();
    lcd.print(autoAngle);
    myServo.write(autoAngle);
  } else {
    // Manual mode
    int potValue = analogRead(potPin);
    int angle = map(potValue, 0, 1023, 0, 180);
    lcd.clear();
    lcd.print(angle);
    delay(100);
    myServo.write(angle);
  }
  delay(10);
}