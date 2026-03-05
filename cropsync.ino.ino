// === Pin Definitions ===
#define X_IN1 14
#define X_IN2 27

#define Y_IN1 18
#define Y_IN2 19

#define Z_IN1 32
#define Z_IN2 33

#define SOIL_PIN 34    // Soil moisture sensor
#define RELAY_PIN 13   // Relay for solenoid valve

// === Speed & Timing Settings ===
int speedPercent = 30;     // Motor speed (0–100%)
int xDuration = 3000;      // ms
int yDuration = 3000;      // ms
int zDuration = 5000;      // ms (longer since you said Z needs more time)
int cycleDelay = 10000;    // Delay between sequences

// === Soil Moisture Threshold ===
int idealMoisture = 2000; // Adjust after calibration

// === Motor Control (Software PWM) ===
void moveMotorSoft(int in1, int in2, int speedPercent, bool forward, int duration) {
  int onTime = map(speedPercent, 0, 100, 0, 20);  // ON time in ms
  int offTime = 20 - onTime;                      // OFF time in ms
  unsigned long start = millis();

  while (millis() - start < duration) {
    if (forward) {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
    } else {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
    }

    delay(onTime);       // motor ON
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    delay(offTime);      // motor OFF
  }
}

void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(X_IN1, OUTPUT);
  pinMode(X_IN2, OUTPUT);

  pinMode(Y_IN1, OUTPUT);
  pinMode(Y_IN2, OUTPUT);

  pinMode(Z_IN1, OUTPUT);
  pinMode(Z_IN2, OUTPUT);

  // Relay
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Solenoid OFF initially
}

// === Soil Moisture Check ===
void checkSoilAndWater() {
  int soilValue = analogRead(SOIL_PIN);
  Serial.print("Soil Moisture Value: ");
  Serial.println(soilValue);

  if (soilValue > idealMoisture) {
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Soil Dry → Solenoid ON");
  } else {
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Soil Wet → Solenoid OFF");
  }
}

// === Main Loop ===
void loop() {
  // Run FORWARD sequence twice
  for (int i = 0; i < 2; i++) {
    Serial.println("=== Forward Sequence ===");

    Serial.println("X forward...");
    moveMotorSoft(X_IN1, X_IN2, speedPercent, true, xDuration);

    Serial.println("Y forward...");
    moveMotorSoft(Y_IN1, Y_IN2, speedPercent, true, yDuration);

    Serial.println("Z forward...");
    moveMotorSoft(Z_IN1, Z_IN2, speedPercent, true, zDuration);

    checkSoilAndWater();

    delay(cycleDelay);
  }

  // Run BACKWARD sequence twice
  for (int i = 0; i < 2; i++) {
    Serial.println("=== Backward Sequence ===");

    Serial.println("X backward...");
    moveMotorSoft(X_IN1, X_IN2, speedPercent, false, xDuration);

    Serial.println("Y backward...");
    moveMotorSoft(Y_IN1, Y_IN2, speedPercent, false, yDuration);

    Serial.println("Z backward...");
    moveMotorSoft(Z_IN1, Z_IN2, speedPercent, false, zDuration);

    checkSoilAndWater();

    delay(cycleDelay);
  }
}