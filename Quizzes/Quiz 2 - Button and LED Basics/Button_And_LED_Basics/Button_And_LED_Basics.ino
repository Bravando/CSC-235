int led = 3, button = 2;


void setup() {

pinMode(led, OUTPUT);
pinMode(button, INPUT);

}

void loop() {
  digitalWrite(led, digitalRead(button));
}