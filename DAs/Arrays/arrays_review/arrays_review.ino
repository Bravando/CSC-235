
template <typename T, size_t N>
int size(T (&t)[N]);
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
// template <size_t N>
// std::array<std::array<bool, 2>, N> setWasIsInputs(bool(&wasIsInputs)[N][2], int(&buttons)[N]);

  // const is basically C++'s version of final
  // C++ doesn't play nice with changing variables that determine
  // the size of arrays

int leds[] = {3,5,7};
int buttons[] = {2,4,6};
const int LEDSLENGTH = size(leds);
const int BUTTONSLENGTH = size(buttons);
bool wasIsPresseds[][2] = {{false,false},
							{false,false},
							{false,false}};
bool isOns[] = {false, false, false};

void setup() {
  //Serial.begin(9600);
  setInput(buttons);
  setOutput(leds);
}

void loop() {
  
  
  for(int i = 0 ; i < BUTTONSLENGTH ; i++) {
    wasIsPresseds[i][0] = wasIsPresseds[i][1];
  }
  
  for(int i = 0 ; i < BUTTONSLENGTH ; i++) {
    wasIsPresseds[i][1] = digitalRead(buttons[i]);
  }
  
  for(int i = 0 ; i < BUTTONSLENGTH ; i++) {
    isOns[i] = debouncedToggle(wasIsPresseds[i][0],wasIsPresseds[i][1],isOns[i]);
    outputIf(leds[i],isOns[i]);
  }
}

// Helper Functions:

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


// template <size_t N> // must be changed to fit file | is bad coding practice
// std::array<std::array<bool, 2>, N> setWasIsInputs(bool(&wasIsInputs)[N][2], int(&buttons)[N]) {
//   bool wasIss = wasIsInputs;
//   for(auto &wasIs : wasIss) {
// //for(bool (&)[2] : wasIsInputs) {  // Another way to write the above line
//     wasIs[0] = wasIs[1];
//   }
//   for(int i = 0 ; i < N ; ++i) {
//     wasIss[i][1] = digitalRead(buttons[i]);
//   }
//   return wasIssis
//   /*
//   for (auto &wasIs : wasIsInputs) {
//     wasIs[1] = digitalRead(buttons[i++]);   // Another way to write the above for-loop
//   }
//   */
// }
  

  
template <typename T, size_t N>
int size(T (&t)[N]) {
  return N;
}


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
