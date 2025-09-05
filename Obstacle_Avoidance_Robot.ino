#include <Servo.h> 
Servo Myservo;

#define trigPin 11          // Trig Pin Of HC-SR04
#define echoPin 10          // Echo Pin Of HC-SR04

#define MLa 4               // Left motor 1st pin
#define MLb 5               // Left motor 2nd pin
#define MRa 6               // Right motor 1st pin
#define MRb 7               // Right motor 2nd pin

#define enableL 8          // Enable pin for the left motor
#define enableR 9         // Enable pin for the right motor

long duration, distance;

void setup() {
  Serial.begin(9600);

  pinMode(MLa, OUTPUT);     // Set motor pins as OUTPUT
  pinMode(MLb, OUTPUT);
  pinMode(MRa, OUTPUT);
  pinMode(MRb, OUTPUT);
  
  pinMode(enableL, OUTPUT); // Set enable pins as OUTPUT
  pinMode(enableR, OUTPUT);

  pinMode(trigPin, OUTPUT); // Set trig pin as OUTPUT to transmit waves
  pinMode(echoPin, INPUT);  // Set echo pin as INPUT to receive reflected waves

  Myservo.attach(12);

  digitalWrite(enableL, HIGH); // Enable both motors
  digitalWrite(enableR, HIGH);
}

void loop() {
  Serial.begin(9600);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);   
  digitalWrite(trigPin, HIGH); // Transmit waves for 10us
  delayMicroseconds(10);
  duration = pulseIn(echoPin, HIGH); // Receive reflected waves
  distance = duration / 58.2; // Get distance
  Serial.println(distance);
  delay(10);

  if (distance > 15) { // Condition for absence of obstacle
    Myservo.write(90);
    digitalWrite(MRb, HIGH); // Move forward
    digitalWrite(MRa, LOW);
    digitalWrite(MLb, HIGH);                                
    digitalWrite(MLa, LOW);                                                       
  }
  else if ((distance < 10) && (distance > 0)) { // Condition for presence of obstacle
    digitalWrite(MRb, LOW); // Stop
    digitalWrite(MRa, LOW);
    digitalWrite(MLb, LOW);                                
    digitalWrite(MLa, LOW);
    delay(100);
    
    Myservo.write(0);
    delay(500);
    Myservo.write(180);
    delay(500);
    Myservo.write(90);
    delay(500);
    
    digitalWrite(MRb, LOW); // Move backward             
    digitalWrite(MRa, HIGH);
    digitalWrite(MLb, LOW);                                
    digitalWrite(MLa, HIGH);
    delay(500);
    digitalWrite(MRb, LOW); // Stop                
    digitalWrite(MRa, LOW);
    digitalWrite(MLb, LOW);                                
    digitalWrite(MLa, LOW);  
    delay(100);  
    digitalWrite(MRb, HIGH); // Move left
    digitalWrite(MRa, LOW);   
    digitalWrite(MLa, LOW);                                 
    digitalWrite(MLb, LOW);  
    delay(500);
  }
}