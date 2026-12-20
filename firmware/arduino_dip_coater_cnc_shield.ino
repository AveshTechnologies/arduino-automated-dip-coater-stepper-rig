/*
 * Automated Lab Dip Coating Stepper Controller (Arduino Uno + CNC Shield V3 X-Axis)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/automated-dip-coating-lab-process-stepper/
 */

// Standard CNC Shield V3 pinout (X-Axis slot)
#define STEP_PIN    2
#define DIR_PIN     5
#define ENABLE_PIN  8
#define LIMIT_TOP   9
#define LIMIT_BOT   10
#define START_BTN   A0

const float STEPS_PER_MM = 400.0f; // 200 steps/rev * 16 microsteps / 8mm T8 lead

void moveLinearMm(float distanceMm, float speedMmPerMin, bool downDir) {
  long totalSteps = (long)(distanceMm * STEPS_PER_MM);
  unsigned long stepIntervalUs = (unsigned long)(60000000.0f / (speedMmPerMin * STEPS_PER_MM));
  unsigned long halfPeriodUs = max(120UL, stepIntervalUs / 2);

  digitalWrite(DIR_PIN, downDir ? HIGH : LOW);
  for (long i = 0; i < totalSteps; i++) {
    if (downDir && digitalRead(LIMIT_BOT) == LOW) break;
    if (!downDir && digitalRead(LIMIT_TOP) == LOW) break;

    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(halfPeriodUs);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(halfPeriodUs);
  }
}

void homeTop() {
  Serial.println("Homing to upper optical end-stop...");
  digitalWrite(DIR_PIN, LOW);
  while (digitalRead(LIMIT_TOP) == HIGH) {
    digitalWrite(STEP_PIN, HIGH); delayMicroseconds(600);
    digitalWrite(STEP_PIN, LOW);  delayMicroseconds(600);
  }
  Serial.println("Homed at Z = 0 mm.");
}

void runDipCycle(float dipDepthMm, float dipSpeedMmMin, float withdrawSpeedMmMin, unsigned long dwellMs, int cycles) {
  digitalWrite(ENABLE_PIN, LOW); // Enable stepper driver
  for (int c = 1; c <= cycles; c++) {
    Serial.print("Cycle "); Serial.print(c); Serial.println(" — Immersing...");
    moveLinearMm(dipDepthMm, dipSpeedMmMin, true);

    Serial.println("Dwelling inside solution...");
    delay(dwellMs);

    Serial.println("Withdrawing at controlled thin-film speed...");
    moveLinearMm(dipDepthMm, withdrawSpeedMmMin, false);
    delay(2000);
  }
  digitalWrite(ENABLE_PIN, HIGH); // Disable coils to prevent motor heating
  Serial.println("All dip-coating cycles complete.");
}

void setup() {
  Serial.begin(115200);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(LIMIT_TOP, INPUT_PULLUP);
  pinMode(LIMIT_BOT, INPUT_PULLUP);
  pinMode(START_BTN, INPUT_PULLUP);

  digitalWrite(ENABLE_PIN, LOW);
  homeTop();
  digitalWrite(ENABLE_PIN, HIGH);
  Serial.println("Press START button (A0) to begin 3-cycle dip coat (50mm depth, 60mm/min withdrawal).");
}

void loop() {
  if (digitalRead(START_BTN) == LOW) {
    delay(250);
    runDipCycle(50.0f, 120.0f, 60.0f, 5000, 3);
  }
}
