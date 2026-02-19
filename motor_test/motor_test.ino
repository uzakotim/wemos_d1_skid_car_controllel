// Define the shift register pins for Wemos D1 R1
#define MOTORLATCH 2   // D4
#define MOTORCLK   14  // D5
#define MOTORDATA  15  // D8
#define MOTORENABLE 13 // D7

// Motor 1 Speed Pin (PWM)
#define MOTOR1_PWM 5   // D1

void setup() {
  pinMode(MOTORLATCH, OUTPUT);
  pinMode(MOTORCLK, OUTPUT);
  pinMode(MOTORDATA, OUTPUT);
  pinMode(MOTORENABLE, OUTPUT);
  pinMode(MOTOR1_PWM, OUTPUT);

  digitalWrite(MOTORENABLE, LOW); // Enable the shift register
}

void moveForward() {
  // Bitmask for Motor 1 Forward (this varies by shield, usually bit 2 or 3)
  digitalWrite(MOTORLATCH, LOW);
  shiftOut(MOTORDATA, MOTORCLK, MSBFIRST, 0b00000100); 
  digitalWrite(MOTORLATCH, HIGH);
  
  analogWrite(MOTOR1_PWM, 200); // Speed 0-1023 for ESP8266
}

void loop() {
  moveForward();
  delay(2000);
}