#ifndef GENERIC_STATE
#define GENERIC_STATE

#include <LiquidCrystal_I2C.h>
#include <Servo.h>

class GenericState
{
  private:

  LiquidCrystal_I2C &lcd;
  Servo &servoUsed;
  bool newData;

  void setDataSentFlag(bool dataSentFlag);

  protected:

  void openMotor();

  void closeMotor();

  void changeMotorOpenness(int openness);

  void writeOnDisplay(char* firstRow, char* secondRow);

  void writeOnLine(int row, char* text);

  void clearLCD();
  
  void clearLCDLine(int line);

  int servoRead();

  bool hasDataBeenSent();

  public:

  GenericState(
    Servo &servo,
    LiquidCrystal_I2C &lcdRef
  );

  virtual ~GenericState() {}
  
  // virtual GenericState* changeState();

  // virtual void changeMode();

  virtual void enterState() = 0;

  virtual GenericState* update(String data_read) = 0;

  virtual void exitState() = 0;

  String recvOneChar();

};

#endif
