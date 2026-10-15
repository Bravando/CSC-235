/*
	Stephen Brian Long, September 2026
*/

/*		Hello Worlding the Button
int button2 = 2;

void setup()
{
  pinMode(button2, INPUT);
  
  Serial.begin(9600);
}

void loop()
{
  Serial.println(digitalRead(button2));
}
*/

int greenL = 2, yellowL = 3, orangeL = 4, blueL = 5, redL = 6;
int button7 = 7;
int rgbRedPin = 8, rgbGreenPin = 9, rgbBluePin = 10;

void setup()
{
  setOutput(2,6);
  setInput(7);
  setOutput(rgbRedPin,rgbBluePin);
  
  
  Serial.begin(9600);
}

void loop()
{
	//testOutput(greenL, redL);
  
	//outputIfInput(greenL, button7); // part 1
  
	//outputsAfterAnother(greenL, redL, 500); // part 2
  
	//buttonThenCycleOutputs(button7, greenL, redL, 250); // part 3
  
	//cycleRGB(rgbRedPin, rgbGreenPin, rgbBluePin, 500); // part 4
  
	cycleRGBOnInput(button7, rgbRedPin, 
                    rgbGreenPin, rgbBluePin, 500);
  
}


// Part 1
void outputIfInput(int output, int input){
  if(digitalRead(input)){
   digitalWrite(output, HIGH); 
  } else {
   digitalWrite(output, LOW); 
  }
}
// End Part 1

// Part 2

void outputsAfterAnother(int firstPin, int lastPin, int millisBetween) {
	outputsAfterAnother(true, firstPin, lastPin, millisBetween);
}

void outputsAfterAnother(boolean willReverse, int firstPin, int lastPin, int millisBetween) {
    onAfterAnother(firstPin, lastPin, millisBetween);
  //Serial.println("finish on");
  if(willReverse){
    //Serial.println("reverse");
    offAfterAnother(lastPin, firstPin, millisBetween);
  } else {
    offAfterAnother(firstPin, lastPin, millisBetween);
  }
}

void outputsAfterAnother(int firstPin, int lastPin, int millisBetween, boolean willSetOn) {
  if(willSetOn){
    onAfterAnother(firstPin, lastPin, millisBetween);
  } else {
    offAfterAnother(firstPin, lastPin, millisBetween);
  }
}

void onAfterAnother(int firstPin, int lastPin, int millisBetween){
  	  if(firstPin < lastPin){
  			for(int i = firstPin; i <= lastPin; i++){
    		digitalWrite(i, HIGH);
   			delay(millisBetween);
 			}
      } else {
        	for(int i = firstPin; i >= lastPin; i--){
    		digitalWrite(i, HIGH);
    		delay(millisBetween);
  			}
      }
}

void offAfterAnother(int firstPin, int lastPin, int millisBetween){
  /*Serial.println("start off");
  Serial.println(firstPin);
  Serial.println(lastPin);
  Serial.println(millisBetween);*/
  	  if(firstPin < lastPin){
 //Serial.println("We shouldn't be here");
  			for(int i = firstPin; i <= lastPin; i++){
    		digitalWrite(i, LOW);
   			delay(millisBetween);
              //Serial.println(i);
 			}
      } else {
        	for(int i = firstPin; i >= lastPin; i--){
    		digitalWrite(i, LOW);
    		delay(millisBetween);
              //Serial.println(i);
  			}
      }
}

// End Part 2

// Part 3

void buttonThenCycleOutputs(int button, int firstOut, int lastOut, int millisBetween){
  if(digitalRead(button)){
   outputsAfterAnother(firstOut, lastOut, millisBetween);
  }
}

// End Part 3

// Part 4

void setRGBRed(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

void setRGBGreen(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, LOW);
}

void setRGBBlue(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, HIGH);
}

void setRGBYellow(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, LOW);
}

void setRGBMagenta(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, HIGH);
}

void setRGBTeal(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH);
}

void setRGBWhite(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH);
}

void setRGBOff(int redPin, int greenPin, int bluePin){
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

void cycleRGB(int redPin, int greenPin, int bluePin, int millisBetween){
  setRGBRed(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBGreen(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBBlue(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBYellow(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBMagenta(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBTeal(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBWhite(redPin, greenPin, bluePin);
  delay(millisBetween);
  setRGBOff(redPin, greenPin, bluePin);
  delay(millisBetween);
}

// End Part 4

// Part 5

void cycleRGBOnInput(int input, int redPin, int greenPin, 
                     int bluePin, int millisBetween) {
  if(digitalRead(input)){
   cycleRGB(redPin, greenPin, bluePin, millisBetween); 
  }
}

// End Part 5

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