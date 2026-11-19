// Timer.cpp
#include "Timer.h"

Timer::Timer(unsigned long length) {
    waitTime = length;
    startTime = millis();
  }

void Timer::reset() {
  startTime = millis();
}

bool Timer::isTimeUp() {
  if(millis() > startTime + waitTime) { return true; }
  return false;
}

bool Timer::timesUp() {
  bool isOver = isTimeUp();

  if(isOver) { reset(); }
  return isOver;
}