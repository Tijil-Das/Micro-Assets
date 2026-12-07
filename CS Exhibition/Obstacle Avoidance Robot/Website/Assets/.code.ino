#include <Servo.h>

Servo Myservo;

#define trigPin 9       // Trig pin of HC-SR04
#define echoPin 8       // Echo pin of HC-SR04
#define MLa 4           // Left motor 1st pin
#define MLb 5           // Left motor 2nd pin
#define MRa 6           // Right motor 1st pin
#define MRb 7           // Right motor 2nd pin

long duration, distance;

void setup() {
    Serial.begin(9600);
    pinMode(MLa, OUTPUT);
    pinMode(MLb, OUTPUT);
    pinMode(MRa, OUTPUT);
    pinMode(MRb, OUTPUT);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    Myservo.attach(10); // Servo attached to pin 10
}

void loop() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH); // Transmit ultrasonic wave
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    distance = duration / 58.2;  // Convert to cm
    Serial.println(distance);
    delay(10);

    if (distance > 15) {
        Myservo.write(90);
        digitalWrite(MRb, HIGH);   // Move forward
        digitalWrite(MRa, LOW);
        digitalWrite(MLb, HIGH);
        digitalWrite(MLa, LOW);
    } else if (distance < 15 && distance > 0) {
        digitalWrite(MRb, LOW);    // Stop
        digitalWrite(MRa, LOW);
        digitalWrite(MLb, LOW);
        digitalWrite(MLa, LOW);
        delay(100);

        Myservo.write(0);          // Scan right
        delay(500);
        Myservo.write(180);        // Scan left
        delay(500);
        Myservo.write(90);         // Return to center
        delay(500);

        digitalWrite(MRb, LOW);    // Move backward
        digitalWrite(MRa, HIGH);
        digitalWrite(MLb, LOW);
        digitalWrite(MLa, HIGH);
        delay(500);

        digitalWrite(MRb, LOW);    // Stop
        digitalWrite(MRa, LOW);
        digitalWrite(MLb, LOW);
        digitalWrite(MLa, LOW);
        delay(100);

        digitalWrite(MRb, HIGH);   // Move left
        digitalWrite(MRa, LOW);
        digitalWrite(MLa, LOW);
        digitalWrite(MLb, LOW);

        delay(500);
    }
}
