
#include <Servo.h>

// Pin configuration
const int trigPin = 7;
const int echoPin = 6;
const int servoPin = 4;
const int moisturePin = A5;  // Analog pin

// Servo motor
Servo sortingServo;

// Servo positions
const int CENTER_ANGLE = 90;
const int WET_ANGLE = 30;
const int DRY_ANGLE = 150;

// Detection distance
const int DETECTION_DISTANCE = 15;

// Moisture calibration values
const int DRY_RAW = 1015;
const int WET_RAW = 600;

const int MOISTURE_THRESHOLD = 50;

bool objectProcessed = false;

// Measure distance
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  long distance = duration * 0.0343 / 2;

  return distance;
}

// Read and average moisture sensor
int getMoisture() {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(moisturePin);
    delay(20);
  }

  return total / 10;
}

// Convert raw reading to percentage
int getMoisturePercentage(int rawValue) {
  int percentage = map(
    rawValue,
    DRY_RAW,
    WET_RAW,
    0,
    100
  );

  return constrain(percentage, 0, 100);
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  sortingServo.attach(servoPin);
  sortingServo.write(CENTER_ANGLE);

  Serial.println("SMART WASTE SEGREGATION SYSTEM");
  Serial.println("System Started Successfully");
}

void loop() {

  long distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Detect waste
  if (distance <= DETECTION_DISTANCE &&
      distance > 0 &&
      !objectProcessed) {

    objectProcessed = true;

    Serial.println("Waste Detected!");

    delay(500);

    // Read analog moisture sensor
    int moistureRaw = getMoisture();

    int moisturePercent =
      getMoisturePercentage(moistureRaw);

    Serial.print("Moisture Raw Value: ");
    Serial.println(moistureRaw);

    Serial.print("Moisture Percentage: ");
    Serial.print(moisturePercent);
    Serial.println("%");

    // Classify waste
    if (moisturePercent >= MOISTURE_THRESHOLD) {

      Serial.println("WET WASTE DETECTED");

      sortingServo.write(WET_ANGLE);

    } else {

      Serial.println("DRY WASTE DETECTED");

      sortingServo.write(DRY_ANGLE);
    }

    delay(2000);

    // Return servo to center
    sortingServo.write(CENTER_ANGLE);

    Serial.println("Sorting Completed");
    Serial.println("----------------------");
  }

  // Reset after object removal
  if (distance > DETECTION_DISTANCE + 5) {
    objectProcessed = false;
  }

  delay(200);
}
