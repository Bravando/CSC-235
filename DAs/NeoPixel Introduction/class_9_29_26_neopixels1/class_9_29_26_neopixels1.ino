#include <Adafruit_NeoPixel.h>

// The Resistor is not necessarily required.

template <typename T, size_t N>
int size(T (&t)[N]);

template <size_t N>
void alternateStrip(uint32_t(&colors)[N], int startI, int endI);
template <size_t N>
void alternateStrip(uint32_t(&colors)[N]);

template <size_t N>
void setInput(int(&pins)[N]);
template <size_t N>
void setOutput(int(&pins)[N]);
template <size_t N>
void testOutput(int(&pins)[N]);
template <size_t N>
void blink(int(&pins)[N], int milliDelay, bool isAtOnce);
template <size_t N>
void blinkAll(int(&pins)[N], int milliDelay);
template <size_t N>
void blinkEach(int(&pins)[N], int milliDelay);

Adafruit_NeoPixel strip(10, 2);
uint32_t red = strip.Color(255,0,0);
uint32_t blue = strip.Color(0,0,255);
uint32_t green = strip.Color(0,255,0);
uint32_t violet = strip.Color(255,0,255);
uint32_t off = strip.Color(0,0,0);
uint32_t colorList[2] = {red, off};


// In Class

// void setup() {
//   strip.begin();
//   strip.setBrightness(50); // max is 255
// }

// void loop() {
//   //strip.setPixelColor(4, myColor);
//   setStripColor(myColor);
//   strip.show();
//   delay(1000);
//   //strip.setPixelColor(4, off);
//   strip.clear();
//   strip.show();
//   delay(1000);
// }


// Part 1

// void setup() {
//   strip.begin();
//   strip.setBrightness(50); // max is 255
// }

// void loop() {
//   setStripColor(myColor);
//   strip.show();
// }


// Part 2

void setup() {
  strip.begin();
  strip.setBrightness(50); // max is 255
}

void loop() {
  alternateStrip(red, violet, green);
  strip.show();
}


//  Part 3

// void setup() {
//   strip.begin();
//   strip.setBrightness(50); // max is 255
// }

// void loop() {
//   travelingLight(myColor, 100);
// }


// Helper Functions:


  
template <typename T, size_t N>
int size(T (&t)[N]) {
  return N;
}

	// NeoPixels

void setStripColor(uint32_t color, int start, int end) {
  for(int i = start ; i < end+1 ; i++) {
    strip.setPixelColor(i,color);
  }
}
void setStripColor(uint32_t color) {
  setStripColor(color, 0, strip.numPixels());
}

/*
Adafruit_NeoPixel setStripColor(Adafruit_NeoPixel strip, uint32_t color) {
  Adafruit_NeoPixel newStrip = strip;
  for(int i = 0 ; i < newStrip.numPixels() ; i++) {
    strip.setPixelColor(i,color);
  }
  return newStrip;
} */

void graduateStrip(uint32_t color, int millisBetween, int startI, int endI) {
  for(int i = startI ; i <= endI ; i++) {
    strip.setPixelColor(i,color);
    delay(millisBetween);
  }
}
void blinkStrip(uint32_t color, int millisBetween, int startI, int endI) {
  uint32_t off = strip.Color(0,0,0);
  for(int i = startI ; i <= endI ; i++) {
    strip.setPixelColor(i,color);
  }
    delay(millisBetween);
  for(int i = startI ; i <= endI ; i++) {
    strip.setPixelColor(i,off);
  }
    delay(millisBetween);
}
void blinkStrip(uint32_t color, int millisBetween) {
  blinkStrip(color, millisBetween,0,strip.numPixels());
}

template <size_t N>
void alternateStrip(uint32_t(&colors)[N], int startI, int endI){
  for(int i = startI ; i <=endI ; i++) {
    strip.setPixelColor(i,colors[i%N]);
    //strip.setPixelColor(i,color[i % size(colors)]);
  }
}
template <size_t N>
void alternateStrip(uint32_t(&colors)[N]){
  alternateStrip(colors, 0, (int)strip.numPixels());
}
void alternateStrip(uint32_t c1, uint32_t c2, uint32_t c3){
  uint32_t colors[3] = {c1, c2, c3};
  alternateStrip(colors);
}

void travelingLight(uint32_t color, int millisTillNext, int firstLed, int lastLed) {
  static int neoI = firstLed;
  
  strip.clear();
  strip.setPixelColor(neoI,color);
  strip.show();
  
  delay(millisTillNext);
  neoI++;
  neoI = ((neoI-firstLed)%(lastLed-firstLed))+firstLed;
}

void travelingLight(uint32_t color, int millisTillNext) {
  travelingLight(color, millisTillNext, 0, ((int)strip.numPixels()));
}





	// Other

void outputIf(int output, int input){
  digitalWrite(output,digitalRead(input));
}
void outputIf(int output, bool isActive){
  digitalWrite(output, isActive);
}


void setOutput(int firstPin, int lastPin){
  for(int i = firstPin ; i <= lastPin ; i++){
    setOutput(i);
  }
}

/**
 * Sets each item in the Array to be an output.
 */
template <size_t N>
void setOutput(int(&pins)[N]){
  for(auto &pin : pins){
    setOutput(pin);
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

template <size_t N>
void setInput(int(&pins)[N]){
  for(auto &pin : pins){
    setInput(pin);
  }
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

template <size_t N>
void testOutput(int(&pins)[N]) {
  for (auto &pin : pins){
    testOutput(pin);
  }
}

bool debouncedToggle(bool wasInput, bool isInput, 
                        bool isToggled) {
  if (wasInput && !isInput) {
    isToggled = !isToggled;
    delay(15);
  }
  return isToggled;
}
bool debouncedOutput(bool wasInput, bool isInput) {
  if (wasInput && !isInput) {
    delay(15);
    return true;
  } else {
  return false;
  }
}

/* Template for toggling arrays
				// Toggling with separate was and is bool arrays
  for(int i = 0 ; i < N ; i++) {
    isToggled[i] = debouncedToggle(wasPressed[i],isPressed[i],isToggled[i]);
  }
  				// Toggling with a single compound wasIs bool array
  for(int i = 0 ; i < size(wasIsPressed) ; i++) {
    isToggled[i] = debouncedToggle(wasIsPressed[i][0],wasIsPressed[i][1],isToggled[i]);
  }
*/

template <size_t N>
void setWasIsInputs(bool(&wasInputs)[N], bool(&isInputs)[N], int(&buttons)[N]) {
  for(int i = 0 ; i < N ; i++) {
    wasInputs[i] = isInputs[i];
  }
  for(int i = 0 ; i < N ; i++) {
    isInputs[i] = digitalRead(buttons[i]);
  }
}

/*
template <size_t N> // must be changed to fit file | is bad coding practice
std::array<std::array<bool, 2>, N> setWasIsInputs(bool(&wasIsInputs)[N][2], int(&buttons)[N]) {
  bool wasIss = wasIsInputs;
  for(auto &wasIs : wasIss) {
//for(bool (&)[2] : wasIsInputs) {  // Another way to write the above line
    wasIs[0] = wasIs[1];
  }
  for(int i = 0 ; i < N ; ++i) {
    wasIss[i][1] = digitalRead(buttons[i]);
  }
  return wasIssis
  /*
  for (auto &wasIs : wasIsInputs) {
    wasIs[1] = digitalRead(buttons[i++]);   // Another way to write the above for-loop
  }
  *//*}
  */


void blink(int pin, int milliDelay) {
  digitalWrite(pin, HIGH);
  delay(milliDelay);
  digitalWrite(pin, LOW);
  delay(milliDelay);
}

template <size_t N>
void blink(int(&pins)[N], int milliDelay, bool isAtOnce) {
  if(isAtOnce) {
    blinkAll(pins, milliDelay);
  } else {
    blinkEach(pins, milliDelay);
  }
}

template <size_t N>
void blinkAll(int(&pins)[N], int milliDelay) {
  for(int pin : pins) {
    digitalWrite(pin, HIGH);
  }
  delay(milliDelay);
  for(int pin : pins) {
    digitalWrite(pin, LOW);
  }
}

template <size_t N>
void blinkEach(int(&pins)[N], int milliDelay) {
  for(int pin : pins) {
    digitalWrite(pin, HIGH);
    delay(milliDelay);
  }
  for(int pin : pins) {
    digitalWrite(pin, LOW);
    delay(milliDelay);
  }
}