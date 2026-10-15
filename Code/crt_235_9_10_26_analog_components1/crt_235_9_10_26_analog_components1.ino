/*
	Stephen Brian Long, September 2026
*/

int potPin = A0, rgbRed = 3, rgbGreen = 5, rgbBlue = 6;
int potVal;

// Thresholding example
int halfWay = 512, 
	aQuarterWay = halfWay/2, 
	threeQuartersWay = halfWay+aQuarterWay;

// Mapping example
int motorAngle = 0;

// Toggle example
int oldPotVal;

void setup() {
  Serial.begin(9600);
  pinMode(potPin, INPUT);
  setOutput(rgbRed, rgbBlue);
}

void loop() {
  oldPotVal = potVal;
  potVal = analogRead(potPin);
  
  // Part 1
  
  // checkState(potVal, oldPotVal, halfWay, rgbRed);
  // checkState(potVal, oldPotVal, halfWay, rgbGreen);
  // checkState(potVal, oldPotVal, halfWay, rgbBlue);
  
  // End Part 1
  
  // Part 2
  
  // checkState(potVal, oldPotVal, aQuarterWay, rgbRed);
  // checkState(potVal, oldPotVal, halfWay, rgbGreen);
  // checkState(potVal, oldPotVal, threeQuartersWay, rgbBlue);
  
  // End Part 2
  
  // Part 3
  
  // analogWrite(rgbRed, analogToRgb(potVal));
  
  // End Part 3

  // Part 4 (Screw Tinkercad and it's lack of lambdas
  
  // blinkPastThreshold(potVal, oldPotVal, halfWay, rgbRed);
  
  // End Part 4
  
  //Serial.println(potVal);
  
  /*       // 2-tiered thresholding
  if(potVal > halfWay) {
   Serial.println("Lechonk"); 
  } else {
    Serial.println("Lechump");
  }
  */
  
  /*      // 4-tiered thresholding
    if(potVal <= aQuarterWay) {
    Serial.println(0);
  } else if(potVal <= halfWay) {
    Serial.println(1);
  } else if(potVal <= threeQuartersWay) {
    Serial.println(2);
  } else {
    Serial.println(3);
  }
  */
  
  
  // Mapping: Translating ranges
  
  /*
  motorAngle = maxFromAnalog(potVal, 180);
  
  Serial.print("potVal: ");
  Serial.println(potVal);
  Serial.print("motorAngle: ");
  Serial.println(motorAngle);
  */
  
  // Toggle
  
  // if(oldPotVal < potVal) {
  //   //Serial.println("VROOM");
  //   delay(15);
  //   if(oldPotVal < halfWay &&
  //      potVal > halfWay) {
  //     Serial.println("You're goin too fast!");
  //   }
  // } else if(oldPotVal > potVal) {
  //   //Serial.println("SRRRT");
  } 
  
  
  // Pulse Width Modulation
  // Turns on and off rapidly to emulate partial output
  // Use analogWrite(ledPin, int within (0, 255))
  
}

void checkState(int analogVal, int pastVal, int threshold, int binaryOut) {
  if (pastVal < threshold && analogVal > threshold) {
    digitalWrite(binaryOut, HIGH);
  } else if(pastVal > threshold && analogVal < threshold) {
    digitalWrite(binaryOut, LOW);
  }
}

void blinkPastThreshold(int analogVal, int pastVal, int threshold, int binaryOut) {
  if (pastVal < threshold && analogVal > threshold) {
    blink(binaryOut);
  }
}


int mapFromAnalog(int analogVal, int min, int max) {
  return map(analogVal, 0, 1023, min, max);
}

int maxFromAnalog(int analogVal, int max) {
  return mapFromAnalog(analogVal, 0, max);
}

int analogToRgb(int analogVal) {
  return maxFromAnalog(analogVal, 255);
}


void blink(int ledPin) {
  digitalWrite(ledPin, HIGH);
  delay(500);
  digitalWrite(ledPin, LOW);
}


// Helper Functions:

void outputIf(int output, int input){
  digitalWrite(output,digitalRead(input));
}
void outputIf(int output, boolean isActive){
  digitalWrite(output, isActive);
}


void setOutput(int firstPin, int lastPin){
  for(int i = firstPin ; i <= lastPin ; i++){
    setOutput(i);
  }
}
void setOutput(int pin){
  pinMode(pin, OUTPUT);
}

void setInput(int firstPin, int lastPin){
  for(int i = firstPin ; i <= lastPin ; i++){
    setInput(i);
  }
}
void setInput(int pin){
  pinMode(pin, INPUT);
}

void testOutput(int pin){
  digitalWrite(pin,HIGH);
  delay(500);
  digitalWrite(pin,LOW);
  delay(500);
}
void testOutput(int firstPin, int lastPin) {
  for (int i = firstPin; i <= lastPin; i++){
    testOutput(i);
  }
}
boolean debouncedToggle(boolean wasPressed, boolean isPressed, 
                        boolean isToggled) {
  if (wasPressed && !isPressed) {
    isToggled = !isToggled;
    delay(15);
  }
  return isToggled;
}