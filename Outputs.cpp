#include <Arduino.h>
#include "Outputs.h"

psOutput::psOutput(uint8_t aPin, uint8_t aOutputId){
  _pin = aPin;
  id = aOutputId;

  state = UIT;

  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, HIGH);
}

void psOutput::setState(uint8_t aState){
  state = aState;
  if(state == AAN){
    digitalWrite(_pin, LOW);
  } else {
    digitalWrite(_pin, HIGH);    
  }  
}