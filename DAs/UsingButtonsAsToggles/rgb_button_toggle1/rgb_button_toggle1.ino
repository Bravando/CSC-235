/*
	Stephen Brian Long, September 2026
*/

int button2 = 2, button3 = 3, button4 = 4;
int rgbRed = 7, rgbGreen = 6, rgbBlue = 5;
boolean is2Pressed = false, is3Pressed = false, is4Pressed = false, 
		was2Pressed = false, was3Pressed = false, was4Pressed = false, 
		redIsOn = false, greenIsOn = false, blueIsOn = false;

void setup() {
/*class Serial{
  	void begin(int baudRate){
    	...
    }
  } */
  
  Serial.begin(9600);
  
  setInput(button2, button4);
  setOutput(rgbBlue, rgbRed);
}

void loop() {
  //Serial.println(isActive);
  //isActive = digitalRead(button2);
  
  
  was2Pressed = is2Pressed;
  was3Pressed = is3Pressed;
  was4Pressed = is4Pressed;
  is2Pressed = digitalRead(button2);
  is3Pressed = digitalRead(button3);
  is4Pressed = digitalRead(button4);
  //Serial.println(is4Pressed);
  redIsOn = debouncedToggle(was2Pressed, is2Pressed, redIsOn);
  greenIsOn = debouncedToggle(was3Pressed, is3Pressed, greenIsOn);
  blueIsOn = debouncedToggle(was4Pressed, is4Pressed, blueIsOn);

  outputIf(rgbRed, redIsOn);
  outputIf(rgbGreen, greenIsOn);
  outputIf(rgbBlue, blueIsOn);
}

boolean debouncedToggle(boolean wasPressed, boolean isPressed, 
                     boolean isToggled) {
  
  if (wasPressed && !isPressed) {
   isToggled = !isToggled;
  delay(15);
  }
  return isToggled;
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