int sensor = 2; // Connected to digital output of KY-038 sound sensor module
int led = 13; // Connected to postive of led
boolean is_on = false, wasFound = false, isFound; //To determine/track if led is on or off

void setup() {
  pinMode(sensor, INPUT); //Setting the pin to input for reading data
  pinMode(led, OUTPUT); //Setting the pin to output for turning the led on/off

}

void loop() {
  wasFound = isFound;
  isFound = digitalRead(sensor); //Reading data from sensor and storing in variable

  is_on = debouncedToggle(wasFound,isFound,is_on);

  digitalWrite(led, is_on);
}

bool debouncedToggle(bool wasInput, bool isInput,
                     bool isToggled) {
  if (wasInput && !isInput) {
    isToggled = !isToggled;
    delay(15);
  }
  return isToggled;
}
