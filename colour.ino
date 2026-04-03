#include <Servo.h>

Servo servo1;
Servo servo2;

// TCS3200 Pins
#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define sensorOut 8

int redValue = 0;
int greenValue = 0;
int blueValue = 0;

void setup() {

  servo1.attach(9);
  servo2.attach(10);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);

  servo1.write(180);
  servo2.write(40);
}

void loop() {

  // Move ball to detection position
  servo1.write(90);
  delay(2000);

  detectColor();

  // Sort based on detected color
  if (redValue < greenValue && redValue < blueValue) {
    Serial.println("RED Detected");
    servo2.write(40);      // RED → 0°
  }
  else if (greenValue < redValue && greenValue < blueValue) {
    Serial.println("GREEN Detected");
    servo2.write(90);     // GREEN → 90°
  }
  else if (blueValue < redValue && blueValue < greenValue) {
    Serial.println("BLUE Detected");
    servo2.write(150);    // BLUE → 180°
  }

  delay(2000);

  // Push ball
  servo1.write(40);
  delay(2000);

  // Reset
  servo1.write(180);
  delay(2000);
}

void detectColor() {

  // RED
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  redValue = pulseIn(sensorOut, LOW);

  // GREEN
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  greenValue = pulseIn(sensorOut, LOW);

  // BLUE
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blueValue = pulseIn(sensorOut, LOW);

  Serial.print("R: ");
  Serial.print(redValue);
  Serial.print(" G: ");
  Serial.print(greenValue);
  Serial.print(" B: ");
  Serial.println(blueValue);

  delay(500);
}
