/*
	Stephen Brian Long, September 2026
*/


int green = 0,
	orange = 1,
	yellow = 2,
	blue = 3,
	white = 4;

void setup(){
	//Serial.begin(9600);
  	//Serial.println("Hola, 235!");
  for(int i = 0;i<=4;i++){
  	pinMode(i, OUTPUT);
  }
}

void loop(){/*
  	Serial.print("On the same line, print: ");
	Serial.println("Woo hoo!");*/
  	digitalWrite(green, HIGH);
  	delay(1000);
  	digitalWrite(orange, HIGH);
  	delay(1000);
  	digitalWrite(yellow, HIGH);
  	delay(1000);
  	digitalWrite(blue, HIGH);
  	delay(1000);
  	digitalWrite(white, HIGH);
  	delay(1000);
  	digitalWrite(green, LOW);
  	delay(1000);
  	digitalWrite(orange, LOW);
  	delay(1000);
  	digitalWrite(yellow, LOW);
  	delay(1000);
  	digitalWrite(blue, LOW);
  	delay(1000);
  	digitalWrite(white, LOW);
  	delay(1000);
}