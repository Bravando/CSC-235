/*
	Stephen Brian Long, September 2026
*/

int button2 = 2;
int yellowPin = 3;
boolean isPressed = false, wasPressed = false, isOn = false;
int whenPressed = 0, buttonCooldown = 250;

void setup() {
/*class Serial{
  	void begin(int baudRate){
    	...
    }
  } */
  
  Serial.begin(9600);
  
  setInput(button2);
  setOutput(yellowPin);
}

void loop() {
  //Serial.println(isActive);
  //isActive = digitalRead(button2);
  
  
  wasPressed = isPressed;
  isPressed = digitalRead(button2);
  isOn = debouncedToggle(wasPressed, isPressed, isOn);

  outputIf(yellowPin, isOn);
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