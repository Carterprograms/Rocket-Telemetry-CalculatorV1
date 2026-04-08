#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin();

  Serial.println("Initializing MPU6050...");

  mpu.initialize();

  Serial.println("Initialization done.");
}

  float lastMotion = 0;
  bool launched = false;
  int triggerCounter = 0;

void loop() {
  // put your main code here, to run repeatedly:
  int16_t ax, ay, az;

  mpu.getAcceleration(&ax, &ay, &az);

  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;

  float ax_ms2 = ax_g * 9.81;
  float ay_ms2 = ay_g * 9.81;
  float az_ms2 = az_g * 9.81;

  float axf = (float)ax / 16384.0;
  float ayf = (float)ay / 16384.0;
  float azf = (float)az / 16384.0;

  float mag = sqrt(axf*axf + ayf*ayf + azf*azf);

  float motion = abs(mag - 1);

  // Smoothing filter
  motion = motion * 0.85 + lastMotion * 0.15;
  lastMotion = motion;

  // ignore tiny noise
  if (motion < 0.05) motion = 0;

  // Launch Detection Logic
  if (!launched) {
    if (motion > 0.6) {
      triggerCounter++;
    } else {
      triggerCounter = 0;
    }
    // require sustained motion
    if (triggerCounter > 5) {
    Serial.println("LAUNCH DETECTED");
    launched = true;
    }
  }

  // Reset system
  if (launched && motion < 0.05) {
    Serial.println("System stabalized after launch");
    launched = false;
  }

  delay(50);
}
