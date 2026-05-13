#include <Arduino.h>
#include <DHT.h>
#include <Servo.h>

#define TRIG 9
#define ECHO 10
#define DHTPIN 2
#define DHTTYPE DHT22

#define MOTOR_A_PIN 5
#define MOTOR_B_PIN 6

#define OBSTACLE_DIST 30

DHT dht(DHTPIN, DHTTYPE);
Servo motorA;
Servo motorB;

int tickCount = 0;

void stopMotors();

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  motorA.attach(MOTOR_A_PIN);
  motorB.attach(MOTOR_B_PIN);
  dht.begin();
  stopMotors();
  Serial.println("[SYS] Robot started");
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  return duration * 0.034 / 2;
}

void moveForward() {
  motorA.write(180);
  motorB.write(0);
  Serial.println("[MOTOR] Moving forward");
}

void turnRight() {
  motorA.write(180);
  motorB.write(180);
  Serial.println("[MOTOR] Turning right");
}

void turnLeft() {
  motorA.write(0);
  motorB.write(0);
  Serial.println("[MOTOR] Turning left");
}

void stopMotors() {
  motorA.write(90);
  motorB.write(90);
  Serial.println("[MOTOR] Stopped");
}

void loop() {
  long dist = getDistance();
  Serial.print("[HC-SR04] Distance: ");
  Serial.print(dist);
  Serial.println(" cm");

  if (dist > 0 && dist < OBSTACLE_DIST) {
    Serial.println("[SENSOR] Obstacle detected!");
    stopMotors();
    delay(300);
    turnRight();
    delay(600);
  } else {
    moveForward();
  }

  tickCount++;
  if (tickCount % 5 == 0) {
    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();
    if (!isnan(temp) && !isnan(hum)) {
      Serial.print("[DHT22] Temp: ");
      Serial.print(temp);
      Serial.print(" C  Hum: ");
      Serial.print(hum);
      Serial.println(" %");
    } else {
      Serial.println("[DHT22] Sensor read failed");
    }
  }

  delay(200);
}