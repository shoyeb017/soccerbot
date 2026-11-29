// Organized from soccerbot_finally_speed_controll.ino; original logic retained.
// The original speed-state issue is documented in docs/SOURCE_NOTES.md.
#include "SoccerbotConfig.h"

void setup()
{
  pinMode(motorRightA, OUTPUT);
  pinMode(motorRightB, OUTPUT);
  pinMode(motorRightB, OUTPUT);
  pinMode(motorLeftB, OUTPUT);
  Serial.begin(9600);
}

void loop(){
  control();
}

// All the Controls of the Soccer Bot
