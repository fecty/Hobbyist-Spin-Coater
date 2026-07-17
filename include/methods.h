#pragma once
#include <Arduino.h>
#include <Encoder.h>
#include <definitions.h>


void handle_rotary_switch(Encoder* rot)
{
  // Handle Rotary Switch
  if (!digitalRead(ROTARY_SW_PIN))
  {
    rot->write(0);
  }
}