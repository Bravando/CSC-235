// bool isNew = false;
int red = 5, green = 3, blue = 2;
bool isRed = false, isGreen = false, isBlue = false;

void setup() {
  Serial.begin(9600);  // Opening Up Communication
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);

}

void loop() {
  // If and data is available on the serial line, do stuff
  if(Serial.available() > 0) {
    // Read the incoming data
    char incomingData = Serial.read();
    // int incomingData = Serial.parseInt();
    Serial.println(incomingData);
    // isNew = true;
  // } else if (isNew) {
  //   Serial.println();
  //   isNew = false;
    if(incomingData == '4') {
      char nums[3] = {'1','2','3'};
      incomingData = nums[random(0,3)];
    }
    if(incomingData == '1') {
      isRed = !isRed;
    }
    else if(incomingData == '2') {
      isGreen = !isGreen;
    }
    else if(incomingData == '3') {
      isBlue = !isBlue;
    }
    
  }
// Clear any extra noise after incoming data
  while(Serial.available() > 0){
    Serial.read();
  }


  digitalWrite(red, isRed);
  digitalWrite(green, isGreen);
  digitalWrite(blue, isBlue);
}
