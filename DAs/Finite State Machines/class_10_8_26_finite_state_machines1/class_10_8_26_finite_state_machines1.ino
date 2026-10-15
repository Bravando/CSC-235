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
uint32_t red = strip.Color(255,0,0),
			blue = strip.Color(0,0,255),
			green = strip.Color(0,255,0),
			violet = strip.Color(255,0,255),
			teal = strip.Color(0,255,255),
			off = strip.Color(0,0,0);

int buttons[2] = {3,4},
  		downBut = buttons[0],
		upBut = buttons[1],
			 state = 0;
bool wasPresseds[2] = {false,false},
  		isPresseds[2] = {false,false};

void setup() {
  strip.begin();
  setInput(buttons);
  //Serial.begin(9600);
}

void loop() {
  for(int i = 0 ; i < 2 ; i++) {
    wasPresseds[i] = isPresseds[i];
  }
  for(int i = 0 ; i < 2 ; i++) {
    isPresseds[i] = digitalRead(buttons[i]);
  }

  if (debouncedOutput(wasPresseds[0],isPresseds[0])) {
    state = (state-1+3)%3;
    strip.clear();
  }
  if (debouncedOutput(wasPresseds[1],isPresseds[1])) {
    state = (state+1)%3;
    strip.clear();
  }

  switch (state){
    case 0:
    //Serial.println("I is 0");
    travelingLight(violet,25);
    break;
    case 1:
    //Serial.println("Tiz 1");
 	flashingLight(blue,10);
    break;
    case 2:
    //Serial.println("2 much states");
 	moveAlternate3Strip(red,violet,green,100);
    break;
    
    default:
    //Serial.println("AAAAAAAHHHHHH!!!!!!");
    setStripColor(red);
    break;
  }
    
  strip.show();
  
}


// Helper Functions:


  
template <typename T, size_t N>
int size(T (&t)[N]) {
  return N;
}

uint8_t getRed(uint32_t color) {
  return color >> 16 & 0xFF;
}

uint8_t getGreen(uint32_t color) {
  return color >> 8 & 0xFF;
}

uint8_t getBlue(uint32_t color) {
  return color & 0xFF;
}

	// NeoPixels

void setStripColor(uint32_t color, int start, int end) {
  for(int i = start ; i < end+1 ; i++) {
    strip.setPixelColor(i,color);
  }
}
void setStripColor(uint32_t color) {
  setStripColor(color, 0, strip.numPixels()-1);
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
  strip.show();
}
template <size_t N>
void alternateStrip(uint32_t(&colors)[N]){
  alternateStrip(colors, 0, (int)strip.numPixels());
}
void alternateStrip(uint32_t c1, uint32_t c2, uint32_t c3){
  uint32_t colors[3] = {c1, c2, c3};
  alternateStrip(colors);
}

/*
void moveAlternate3Strip(uint32_t c1, uint32_t c2, 
                         uint32_t c3, unsigned long millisTillMove) {
  
  static unsigned long startTime = millis();
  static unsigned int state = 0;
  uint32_t colors[3] = {c1, c2, c3};
  uint32_t finalColors[3];
  
  if(startTime + millisTillMove <= millis()) {
    
    startTime = millis();
    state = (state+1)%3;
  }
  for(int i = state; i < 3+state; i++) {
    finalColors[i] = colors[i%3];
  }
  alternateStrip(finalColors);
}
*/

void moveAlternate3Strip(uint32_t c1, uint32_t c2, 
                         uint32_t c3, unsigned long millisTillMove) {
  
  static unsigned long startTime = millis();
  static unsigned int state = 0;
  
  if(startTime + millisTillMove <= millis()) {
    
    startTime = millis();
    state = (state+1)%3;
  }
  if(state == 0) {
    alternateStrip(c1, c2, c3);
  } else if(state == 1) {
    alternateStrip(c2, c3, c1);
  } else {
    alternateStrip(c3, c1, c2);
  }
}


void travelingLight(uint32_t color, unsigned long millisTillNext,
                    unsigned int firstLed, unsigned int lastLed) {
  
  static unsigned int neoI = firstLed;
  static unsigned long startTime = millis();
  
  if(startTime + millisTillNext <= millis()){
    
    startTime = millis();
  	strip.setPixelColor(neoI,off);
    // increment neoI by one, then check if it is outside of the given range
  	neoI = ((neoI-firstLed+1)%(lastLed-firstLed))+firstLed;
  }
  
  strip.setPixelColor(neoI,color);
  strip.show();
}

void travelingLight(uint32_t color, unsigned long millisTillNext) {
  travelingLight(color, millisTillNext, 0, ((int)strip.numPixels())-1);
}


void bouncingLight(uint32_t color, unsigned long millisTillNext,
                    unsigned int firstLed, unsigned int lastLed) {
  
  static unsigned int neoI = firstLed;
  static unsigned long startTime = millis();
  static bool isRising = true;
  
  if(startTime + millisTillNext <= millis()){
    
    startTime = millis();
  	strip.setPixelColor(neoI,off);
    
    if(isRising) {
      neoI++;
      if(neoI >= lastLed) {
        isRising = false;
      }
    } else {
      neoI--;
      if(neoI <= firstLed) {
        isRising = true;
      }
    }
  }
  
  strip.setPixelColor(neoI,color);
  strip.show();
}

void bouncingLight(uint32_t color, unsigned long millisTillNext) {
  bouncingLight(color, millisTillNext, 0, ((int)strip.numPixels()-1));
}
/*		If you've got time, I would love to know why this version isn't working
void bouncingLight(uint32_t color, unsigned long millisTillNext,
                    unsigned int firstLed, unsigned int lastLed) {
  
  static int neoI = firstLed;
  static unsigned long startTime = millis();
  int trueI = abs(neoI);
  
  if(startTime + millisTillNext <= millis()){
    
    startTime = millis();
  	strip.setPixelColor(trueI,off);
    
    neoI += 1;
    trueI = abs(neoI);
    
    if(neoI >= lastLed) {
      neoI = -lastLed;
    } else if(trueI <= firstLed) {
      neoI = firstLed;
    }
  }
  
  strip.setPixelColor(trueI,color);
  strip.show();
}
*/

void flashingLight(uint32_t color, unsigned long millisChangeBrite,
                    unsigned int firstLed, unsigned int lastLed,
                    unsigned int startBrite, unsigned int endBrite,
                    unsigned int stepSize) {
  
  static unsigned int neoI = firstLed;
  static int brite = startBrite;
  static unsigned long startTime = millis();
  static bool isRising = true;
  
  if(startTime + millisChangeBrite <= millis()){
    
    startTime = millis();
    
    if(isRising) {
      brite += stepSize;
      if(brite > endBrite) {
        isRising = false;
        brite = endBrite;
      }
    } else {
      brite -= stepSize;
      if(brite < 0 || brite < startBrite) { // Because comparing ints and unsigned ints is weird
        isRising = true;
        brite = startBrite;
      }
    }
  }
  double applyBrite = brite/255.0;
  uint8_t r = getRed(color) * applyBrite;
  uint8_t g = getGreen(color) * applyBrite;
  uint8_t b = getBlue(color) * applyBrite;
  for(int i = firstLed; i <= lastLed; i++) {
    strip.setPixelColor(i,r,g,b,brite);
  }
  
  strip.show();
}

void flashingLight(uint32_t color, unsigned long millisChangeBrite,
                    unsigned int stepSize) {
  flashingLight(color, millisChangeBrite, 0, ((int)strip.numPixels()-1),
                 0, 255, stepSize);
}

void flashingLight(uint32_t color, unsigned long millisChangeBrite) {
  flashingLight(color, millisChangeBrite, 0, ((int)strip.numPixels()-1),
                 0, 255, 50);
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

bool timer(unsigned long millisInterval) {
  static unsigned long startTime = millis();
  
  if(startTime + millisInterval <= millis()) {
    startTime = millis();
    return true;
  }
  return false;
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
/*
template <size_t N>
void setWasIsInputs(bool(&wasInputs)[N], bool(&isInputs)[N], int(&buttons)[N]) {
  for(int i = 0 ; i < N ; i++) {
    wasInputs[i] = isInputs[i];
  }
  for(int i = 0 ; i < N ; i++) {
    isInputs[i] = digitalRead(buttons[i]);
  }
}
*/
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