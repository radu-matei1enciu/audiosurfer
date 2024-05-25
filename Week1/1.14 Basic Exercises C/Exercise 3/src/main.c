#include <led.h>
#include <avr/io.h>
#include <util/delay.h>
int main (){
  enableOneLed(0);
  blipLed(0,20);
}