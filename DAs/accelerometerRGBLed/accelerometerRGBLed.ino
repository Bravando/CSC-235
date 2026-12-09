
#include <Wire.h>

// MPU6050 I2C address
int MPU_ADDR = 0x68; // 104

// Threshold var
int xThres = 30000,
    yThres = 30000,
    zThres = 30000;

// RGB LED pins
int redPin = 9;
int greenPin = 10;
int bluePin = 11;

// Accelerometer readings
int16_t accelX, accelY, accelZ,
        pAccelX, pAccelY, pAccelZ;

// LED states
boolean redState = false;
boolean greenState = false;
boolean blueState = false;

void setup() {
  Serial.begin(9600);

  // Set up LED pins
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Start I2C communication
  Wire.begin();

  // Wake up MPU6050 (it starts in sleep mode)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);   // The wakeup "class" in onboard memory
  Wire.write(0);      // The wakeup function call
  Wire.endTransmission();

  Serial.println("MPU6050 ready!");
}

void loop() {

  // Request accelerometer data
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);  // Starting register: accelerometer X
  Wire.endTransmission(false);

  Wire.requestFrom(MPU_ADDR, 6, true);

  // Read two bytes for each axis
  accelX = Wire.read() << 8 | Wire.read();
  accelY = Wire.read() << 8 | Wire.read();
  accelZ = Wire.read() << 8 | Wire.read();

  // Print sensor values for debugging
  // Serial.print("X: ");
  // Serial.println(accelX);
  // Serial.print("  Y: ");
  // Serial.println(accelY);
  // Serial.print("  Z: ");
  // Serial.println(accelZ);

if(toggleDeltaThres(pAccelX,accelX,xThres)) { redState = !redState; }
if(toggleDeltaThres(pAccelY,accelY,yThres)) { greenState = !greenState; }
if(toggleDeltaThres(pAccelZ,accelZ,zThres)) { blueState = !blueState; }

  digitalWrite(redPin, redState);
  digitalWrite(greenPin, greenState);
  // Serial.println(greenState);
  digitalWrite(bluePin, blueState);

  

  delay(50);

  pAccelX = accelX;
  pAccelY = accelY;
  pAccelZ = accelZ;
}

bool toggleThres(int previous, int current, int threshold) {
  bool toggle = previous < threshold && current >= threshold;
  delay(25);
  return toggle;
}

bool toggleDeltaThres(int previous, int current, int threshold) {
  bool toggle = abs(current-previous) > threshold;
  delay(25);
  return toggle;
}
