#include<LiquidCrystal.h>

LiquidCrystal lcd(13,12,11,10,9,8);

#define TRIG_PIN A4

#define ECHO_PIN A5

#define IR_PIN 4

/* Motor */

#define MOTOR_IN1 5

#define MOTOR_IN2 6

/* Buzzer */

#define BUZZER 7

/* GPS */

SoftwareSerial gps(2, 3);

long duration;

int distance;

int irStatus;

void setup() {

pinMode(TRIG_PIN, OUTPUT);

pinMode(ECHO_PIN, INPUT);

pinMode(IR_PIN, INPUT);

pinMode(MOTOR_IN1, OUTPUT);

pinMode(MOTOR_IN2, OUTPUT);

pinMode(BUZZER, OUTPUT);

lcd.begin(16, 2);

Serial.begin(9600);

gps.begin(9600);

lcd.print("SMART SUITCASE");

lcd.setCursor(0,1);

lcd.print("SYSTEM READY");
 

delay(3000);

lcd.clear();

}

void loop() {

/* -------- ULTRASONIC -------- */

digitalWrite(TRIG_PIN, LOW);

delayMicroseconds(2);

digitalWrite(TRIG_PIN, HIGH);

delayMicroseconds(10);

digitalWrite(TRIG_PIN, LOW);

duration = pulseIn(ECHO_PIN, HIGH, 30000);

if (duration == 0) distance = 999; 

else distance = duration * 0.034 / 2;

lcd.clear(); 

lcd.print("Distance:");

lcd.setCursor(0,1);

lcd.print(distance); lcd.print(" cm");

delay(2500);

/* -------- IR SENSOR -------- */

irStatus = digitalRead(IR_PIN);

lcd.clear(); 

lcd.print("IR Sensor:"); 

lcd.setCursor(0,1); 

lcd.print(irStatus == LOW ? "OBJECT" : "NO OBJECT");

delay(2500);

/* -------- CONTROL -------- */

lcd.clear();

lcd.print("System Status:");

lcd.setCursor(0,1);
 

if (irStatus == LOW && distance >= 10 && distance <= 25)

{ 

motorON(); 

digitalWrite(BUZZER, LOW); 

lcd.print("FOLLOW MODE"); 

} 

else if (irStatus == LOW && distance > 25)

{ 

motorOFF(); 

digitalWrite(BUZZER, HIGH); 

lcd.print("USER TOO FAR");

delay(300); 

digitalWrite(BUZZER, LOW); 

} 

else

{ motorOFF(); 

digitalWrite(BUZZER, LOW); 

lcd.print("IDLE MODE"); 

}

delay(3000);// slower cycle

}

/* -------- MOTOR -------- */

void motorON() {

digitalWrite(MOTOR_IN1, HIGH);

digitalWrite(MOTOR_IN2, LOW);

}

void motorOFF()

{ 

digitalWrite(MOTOR_IN1, LOW);

digitalWrite(MOTOR_IN2, LOW);

}
