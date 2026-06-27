#include <Arduino.h>

#define AAN 1
#define UIT 0

class psOutput{
private:
  uint8_t _pin;
public:
  psOutput(uint8_t aPin, uint8_t aRelaisId);

  uint8_t id;
  uint8_t state;

  void setState(uint8_t aState);
};