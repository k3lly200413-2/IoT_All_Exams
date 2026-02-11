#ifndef NO_STATE_H
#define NO_STATE_H

#include "GenericState.h"

class NotAvailableState : public GenericState
{
  private:
  GenericState* previousState;

  public:

  NotAvailableState(
    Servo &servo,
    LiquidCrystal_I2C &lcdRef
  );

  ~NotAvailableState();

  void enterState() override;

  GenericState* update(String data) override;

  void exitState() override;

  void NotAvailableState::setPreviousState(GenericState* previousState);
    
  GenericState* NotAvailableState::getPreviousState();

};


#endif
