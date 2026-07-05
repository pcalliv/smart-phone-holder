#include <LiquidCrystal_I2C.h>
#include <Wire.h>

const int LED = 3;
LiquidCrystal_I2C lcd(0x27, 16, 2);
long duration, inches, cm, duration2, inches2, cm2;
const int PResist = A0;
const int buzzer = 2;

//For RGB LED
const int PIN_RED   = 5;
const int PIN_GREEN = 6;
const int PIN_BLUE  = 7;

//For ultrasonic sensor
const int trigPin = 8;
const int echoPin = 9;
int value;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(PResist, INPUT);

  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
}

void loop() {
  //For LDR (ambient light)
  value = analogRead(PResist);

  //For ultrasonic distance (trigger pulse then read echo)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  inches = microsecondsToInches(duration);
  cm = microsecondsToCentimeters(duration);

  Serial.print(value);
  Serial.println();
  Serial.print(inches);
  Serial.println();
  delay(1000);
  Serial.println();

  //value > 1000 = dark room, remind user to turn on lights / step away from phone
  if (value > 1000) {
    digitalWrite(LED, HIGH);
    tone(buzzer, 500);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("TURN THE");
    lcd.setCursor(0,1);
    lcd.print("LIGHTS ON OR");
    delay(1000);
    noTone(buzzer);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("STOP USING");
    lcd.setCursor(0,1);
    lcd.print("THE PHONE.");
    delay(1000);
  } else {
    //Room is bright enough, just show live distance reading
    digitalWrite(LED, LOW);
    noTone(buzzer);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Distance:");
    lcd.setCursor(0,1);
    lcd.print(inches);
    lcd.print("in, ");
    lcd.print(cm);
    lcd.print("cm");
    delay(1000);
  }

  //RGB zone indicator: red = too close, yellow = too far, green = safe distance (16-18 in)
  if (inches < 16) {
    analogWrite(PIN_RED,   30);
    analogWrite(PIN_GREEN, 0);
    analogWrite(PIN_BLUE,  0);
  } else if (inches > 18) {
    analogWrite(PIN_RED,   30);
    analogWrite(PIN_GREEN, 10);
    analogWrite(PIN_BLUE, 30);
  } else {
    analogWrite(PIN_RED,   0);
    analogWrite(PIN_GREEN, 30);
    analogWrite(PIN_BLUE,  0);
  }
}

//Converts ultrasonic echo duration to inches (speed of sound, round trip)
long microsecondsToInches(long microseconds) {
   return microseconds / 74 / 2;
}

//Converts ultrasonic echo duration to centimeters (speed of sound, round trip)
long microsecondsToCentimeters(long microseconds) {
   return microseconds / 29 / 2;
}
