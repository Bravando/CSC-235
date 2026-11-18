//Timer.h
#ifndef Timer_h
#define Timer_h

#include <Arduino.h>

class Timer {
  private:
    unsigned long startTime,
                  waitTime;

  public:
    Timer(unsigned long length);
    void reset();
    bool isTimeUp();
    bool timesUp();

};

#endif