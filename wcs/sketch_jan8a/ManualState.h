#ifndef MANU_H
#define MANU_H 

#include "GenericState.h"

class ManualState : public GenericState
{
  private:
  // Since int max is 400 and min 0 we might just as well use unsigned int
  // uint_8 is too small for 400
    int first_poten_value;
    int new_poten_value;
    const char firstRowText;
    const char secondRowText;

  public:

    ManualState(
      Servo &servo,
      LiquidCrystal_I2C &lcdRef
    );

    ~ManualState();

    void enterState() override;

    GenericState* update(String data) override;

    void exitState() override;

};


#endif
