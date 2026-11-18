import processing.serial.*;

Serial port;

// button vars
Button button1;
Button button2;
Button button3;
Button button4;


void setup() {
  size(800, 800);
  String portname = "COM3";
  port = new Serial(this, portname, 9600);

  int buttonSize = 150;
  color buttonC = color(10, 255, 210);
  int textSize = buttonSize - 50;

  button1 = new Button(width/4, height/4, buttonSize, buttonC, "1", textSize);
  button2 = new Button(int(width*(3.0/4)), height/4, buttonSize, buttonC, "2", textSize);
  button3 = new Button(width/4, int(height*(3.0/4)), buttonSize, buttonC, "3", textSize);
  button4 = new Button(int(width*(3.0/4)), int(height*(3.0/4)), buttonSize, buttonC, "4", textSize);
}


void draw() {
  drawButtons();
}

void mousePressed() {
  handleButtonPresses();
}

void send(char message) {
  port.write(message);
  //println("message sent: " + message);
}

void drawButtons() {
  background(42);
  button1.render();
  button2.render();
  button3.render();
  button4.render();
}

void handleButtonPresses() {
  if (button1.isPressed()) {
    send('1');
  } else if (button2.isPressed()) {
    send('2');
  } else if (button3.isPressed()) {
    send('3');
  } else if (button4.isPressed()) {
    send('4');
  }
}
