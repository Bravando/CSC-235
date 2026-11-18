/*
 * Orignal code was retrieved from here: 
 * https://projecthub.arduino.cc/mdraber/controlling-8x8-dot-matrix-with-max7219-and-arduino-0c417a
 * 
 * Code was edited by Chris Whitmire
 */

template<typename T, size_t N>
int size(T (&t)[N]);

#include <SPI.h>

#include "Timer.h"

int cs = 3; // can be any digital pin

// Control settings for the MAX7219 Driver for LED dot matrix (DONT CHANGE)
int decodeMode = 9;
int intensity = 10;
int scanLimit = 11;
int shutDown = 12;
int displayTest = 16;

const int rows = 8;

void setup() {
  // put your setup code here, to run once:
  pinMode(cs, OUTPUT);

  // start SPI connection
  SPI.begin();

  // run test to make sure it is working
  sendData(displayTest, 0x01); // start test
  delay(1000);
  sendData(displayTest, 0x00);// stop test

  // set other settings
  sendData(decodeMode, 0x00); // disable bcd mode
  sendData(intensity, 0x0f); // brightness of the leds
  sendData(scanLimit, 0x0f); // scan all digits
  sendData(shutDown, 0x01); // turn on chip

  clear();
}

void loop() {
  
  smileyAnimation();

}

/*
 * Data for sending something to the dot matrix
 */
void sendData(uint8_t address, uint8_t value) {
  // signal that you are about to send data
  digitalWrite(cs, LOW);
  // send the address
  SPI.transfer(address);
  // send the value that should be saved at the address
  SPI.transfer(value);
  // signal that you are done sending data
  digitalWrite(cs, HIGH);
}

void clear() {
// clear the 8 rows of the dot matrix
  for (int i = 1; i<9; i++){
    sendData(i, B00000000);
  }
}

template<typename T, size_t N>
int size(T (&t)[N]) {
  return N;
}

void smileyAnimation() {
  static Timer frameRate(500);
  static int currentFrame = 0;

  uint8_t frames[2][rows] = {
    {
       B01100110
      ,B00000000
      ,B00100100
      ,B00100100
      ,B00000000
      ,B01000010
      ,B00111100
      ,B00000000
    },
    {
       B00000000
      ,B01100110
      ,B00100100
      ,B00100100
      ,B00000000
      ,B01000010
      ,B00111100
      ,B00000000
    }
  };

  if(frameRate.timesUp()) {
    currentFrame++;
    currentFrame %= size(frames);
  }

  for(int i = 1; i <= rows; i++) {
    sendData(i, frames[currentFrame][i-1]);
  }

}
