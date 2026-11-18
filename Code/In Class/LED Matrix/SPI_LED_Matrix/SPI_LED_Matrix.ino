/*
 * Orignal code was retrieved from here: 
 * https://projecthub.arduino.cc/mdraber/controlling-8x8-dot-matrix-with-max7219-and-arduino-0c417a
 * 
 * Code was edited by Chris Whitmire
 */

#include <SPI.h>

int cs = 3; // can be any digital pin

// Control settings for the MAX7219 Driver for LED dot matrix (DONT CHANGE)
int decodeMode = 9;
int intensity = 10;
int scanLimit = 11;
int shutDown = 12;
int displayTest = 16;

const int rows = 8;

uint8_t smile1[rows] = {
   B01100110
  ,B00000000
  ,B00100100
  ,B00100100
  ,B00000000
  ,B01000010
  ,B00111100
  ,B00000000
};

uint8_t smile2[rows] = {
   B00000000
  ,B01100110
  ,B00100100
  ,B00100100
  ,B00000000
  ,B01000010
  ,B00111100
  ,B00000000
};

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

  // sendData(1, B00100100);
  // sendData(2, B00100100);
  // sendData(3, B00100100);
  // sendData(4, B00000000);
  // sendData(5, B00000000);
  // sendData(6, B10000001);
  // sendData(7, B01111110);
  // sendData(8, B00000000);
}

void loop() {
  
  for(int i = 1; i <= rows; i++) {
    sendData(i, smile1[i-1]);
  }

  delay(500);

  for(int i = 1; i <= rows; i++) {
    sendData(i, smile2[i-1]);
  }

  delay(500);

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
