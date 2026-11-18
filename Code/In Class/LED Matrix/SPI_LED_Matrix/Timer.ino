
private unsigned long startTime,
                      waitTime;

Timer(unsigned long waitTime) {
  this.waitTime = waitTime;
  this.startTime = millis();
}

void reset() {
  startTime = millis();
}

private bool isTimeUp() {
  if(millis() > startTime + waitTime) { return true; }
  return false;
}

bool timesUp {
  bool isOver = isTimeUp();

  if(isOver) { reset(); }
  return isOver;
}