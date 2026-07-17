#include <Arduino.h>
#include <Encoder.h>
#include "definitions.h"
#include "utility.h"
#include "methods.h"



Encoder rotary(ROTARY_CLK_PIN, ROTARY_DT_PIN);

long oldPos = -999;
long pos = 0;


void setup()
{
  Serial.begin(BAUD_RATE); // Start Serial
  print_pins();            // Print Defined Pins to Serial
  assign_pin_roles();      // Assign Pin Roles
}

void loop()
{
  pos = rotary.read() / 2 * -1;

  if (pos != oldPos)
  {
    oldPos = pos;
  }
  Serial.print("Rotary Value: ");
  Serial.println(pos);

  handle_rotary_switch(&rotary);
}
