#ifndef AUTO_H
#define AUTO_H 

#include "GenericState.h"

class AutomaticState : public GenericState
{
  private:
  // Since int max is 400 and min 0 we might just as well use unsigned int
  // uint_8 is too small for 400
    unsigned int current_sonar_ping_value;
    unsigned int new_sonar_ping_value;
    const char firstRowText;
    const char secondRowText;

  public:

    AutomaticState(
      Servo &servo,
      LiquidCrystal_I2C &lcdRef
    );

    ~AutomaticState();

    void enterState() override;

    GenericState* update(String data) override;

    void exitState() override;

};


#endif
