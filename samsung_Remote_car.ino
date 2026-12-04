#include <IRremote.hpp>

// Pin configuration for the infrared receiver and L298N motor driver.
// Update these pin assignments if your hardware wiring changes.
#define IR_PIN 2

#define ENA 5
#define IN1 7
#define IN2 8

#define ENB 6
#define IN3 9
#define IN4 10

// Infrared remote command mappings.
// These hexadecimal values correspond to the Samsung remote
// used during development.
// Other compatible remotes may transmit different command values.
// Refer to doc/REMOTE_CONFIGURATION.md for instructions on
// identifying and configuring commands for another remote.
#define FORWARD  0x56
#define BACKWARD 0x14
#define LEFT     0x59
#define RIGHT    0x51
#define STOP     0x55

#define SPEED_UP   0x40 
#define SPEED_DOWN 0x5D  

// Motor speed configuration.
// PWM values range from 0 to 255.
// SPEED_STEP defines the amount of speed adjustment
// for each speed-up or speed-down command.
int motorSpeed = 150;

const int MIN_SPEED = 100;
const int MAX_SPEED = 255;
const int SPEED_STEP = 25;

// Tracks the time of the most recently received IR signal.
// The car automatically stops when no IR signal is received
// within the configured timeout period.
unsigned long lastSignalTime = 0;
const unsigned long signalTimeout = 300;

void setup() {

  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();

  // Initialize the infrared receiver and enable LED feedback.
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("IR REMOTE CONTROL CAR READY");
  Serial.print("Starting Speed: ");
  Serial.println(motorSpeed);
}

void loop() {

  if (IrReceiver.decode()) {

    lastSignalTime = millis();

    // Ignore repeat signals when processing commands.
    // This prevents held buttons from repeatedly executing
    // the same command action.
    if (!(IrReceiver.decodedIRData.flags &
          IRDATA_FLAGS_IS_REPEAT)) {
      
      // Extract the decoded 8-bit command from the received IR signal.
      // This value is compared against the configured remote command mappings.
      uint8_t command =
        IrReceiver.decodedIRData.command;

      Serial.print("Command: 0x");
      Serial.println(command, HEX);

      if (command == FORWARD) {
        Serial.println("FORWARD");
        moveForward();
      }

      else if (command == BACKWARD) {
        Serial.println("BACKWARD");
        moveBackward();
      }

      else if (command == LEFT) {
        Serial.println("LEFT");
        turnLeft();
      }

      else if (command == RIGHT) {
        Serial.println("RIGHT");
        turnRight();
      }

      else if (command == STOP) {
        Serial.println("STOP");
        stopCar();
      }

      else if (command == SPEED_UP) {

        motorSpeed += SPEED_STEP;

        if (motorSpeed > MAX_SPEED) {
          motorSpeed = MAX_SPEED;
        }

        Serial.print("Speed Increased: ");
        Serial.println(motorSpeed);

        updateSpeed();
      }

      else if (command == SPEED_DOWN) {

        motorSpeed -= SPEED_STEP;

        if (motorSpeed < MIN_SPEED) {
          motorSpeed = MIN_SPEED;
        }

        Serial.print("Speed Decreased: ");
        Serial.println(motorSpeed);

        updateSpeed();
      }
    }

    IrReceiver.resume();
  }

  if (millis() - lastSignalTime > signalTimeout) {
    stopCar();
  }
}

// Apply the current motor speed to both motor driver enable pins
// using PWM output.
void updateSpeed() {

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// Movement control functions.
// Each function sets the motor direction and applies the
// currently configured motor speed.
void moveForward() {
  // Set both motors to move forward.

  updateSpeed();

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  // Set both motors to move backward.

  updateSpeed();

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  // Set motors to turn the car left.

  updateSpeed();

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  // Set motors to turn the car right.
  
  updateSpeed();

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Stop both motors by disabling their PWM outputs
// and setting all motor direction pins LOW.
void stopCar() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
