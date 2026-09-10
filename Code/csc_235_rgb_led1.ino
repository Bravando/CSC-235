/*
	Stephen Brian Long, September 2026
*/

/*
INPUT : Provide info to Arduino (Button, Sensor, Lever, etc.)

OUTPUT : Use interact with world using info given (LED, 
*/

int red = 2,
	green = 3,
	blue = 4;

void setup(){
	//Serial.begin(9600);
  	//Serial.println("Hola, 235!");
  for(int i=2;i<=4;i++){
  	pinMode(i, OUTPUT);
  }
}

void loop(){/*
  	Serial.print("On the same line, print: ");
	Serial.println("Woo hoo!");*/
  	digitalWrite(red, HIGH);
  	delay(1000);
  	digitalWrite(green, HIGH);
  	delay(1000);
  	digitalWrite(red, LOW);
  	digitalWrite(blue, HIGH);
  	delay(1000);
  	digitalWrite(red, HIGH);
  	delay(1000);
  	digitalWrite(green, LOW);
  	delay(1000);
  for(int i=2;i<=4;i++){
  	digitalWrite(i, LOW);
  }
}