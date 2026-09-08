/*
	Stephen Brian Long, September 2026
*/

/*
INPUT : Provide info to Arduino (Button, Sensor, Lever, etc.)

OUTPUT : Use interact with world using info given (LED, 
*/

int ledPin = 6;

void setup(){
	Serial.begin(9600);
  	//Serial.println("Hola, 235!");
  	pinMode(ledPin, OUTPUT);
}

void loop(){/*
  	Serial.print("On the same line, print: ");
	Serial.println("Woo hoo!");*/
  	digitalWrite(ledPin, HIGH);
  	delay(1000);
  	digitalWrite(ledPin, LOW);
  	delay(1000);
}