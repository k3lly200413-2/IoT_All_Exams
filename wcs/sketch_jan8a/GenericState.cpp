#include "HardwareSerial.h"
#include "GenericState.h"
#include <Arduino.h>

GenericState::GenericState(
  Servo &servo,
  LiquidCrystal_I2C &lcdRef
)
: servoUsed(servo), lcd(lcdRef)
{
  newData = false;
}
  void GenericState::openMotor()
  {
    servoUsed.write(90);
    Serial.println("esp32/motor_update 100");
    clearLCDLine(1);
    writeOnLine(1, "90");
  }

  void GenericState::closeMotor()
  {
    servoUsed.write(0);
    Serial.println("esp32/motor_update 0");
    clearLCDLine(1);
    writeOnLine(1, "0");
  }

  void GenericState::changeMotorOpenness(int openness)
  {
    servoUsed.write(openness);
    Serial.flush();
    Serial.print("esp32/motor_update ");
    openness = map(openness, 0, 90, 0, 100);
    // Mapped differently to show correctly on the Dashboard
    Serial.println(openness);
    clearLCDLine(1);
    String openness_string = String(openness);
    const char* string_to_display = openness_string.c_str(); 
    writeOnLine(1, string_to_display);
  }

  void GenericState::writeOnDisplay(char* firstRow, char* secondRow)
  {
    clearLCD();
    lcd.setCursor(0, 0);
    lcd.print(firstRow);
    lcd.setCursor(0, 1);
    lcd.print(secondRow);
  }

  void GenericState::writeOnLine(int row, char* text)
  {
    lcd.setCursor(0, row);
    lcd.print(text);
  }

  void GenericState::clearLCDLine(int line)
  {
    for(int n = 0; n < 16; n++) {
      lcd.setCursor(n,line);
      lcd.print(" ");
    }
  }

  void GenericState::clearLCD()
  {
    lcd.clear();
  }

  int GenericState::servoRead()
  {
    return servoUsed.read();
  }

  String GenericState::recvOneChar()
  {
    if (Serial.available() > 0)
    {
      setDataSentFlag(true);
      String string = Serial.readStringUntil("\n");
      string.trim();
      return string;
    }
    return "";
  }

  bool GenericState::hasDataBeenSent()
  {
    return newData;
  }

  void GenericState::setDataSentFlag(bool dataSentFlag)
  {
    newData = dataSentFlag;
  }
