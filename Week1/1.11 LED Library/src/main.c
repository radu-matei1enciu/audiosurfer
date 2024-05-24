#include <led.h>
#include <util/delay.h>
#include <avr/io.h>

int main(){
  enableMultipleLeds(0b00001100); // Enabling led 2 and 3
  _delay_ms(2000);
  lightUpMultipleLeds(0b00011000); // Turning on led 1 and 2 but 1 should not be on since it is not enabled
  _delay_ms(2000);
  lightDownMultipleLeds(0b00001000); //I light down led 2
  _delay_ms(2000);
  lightToggleOneLed(1);// Toggling led 3 
  return 0;
}