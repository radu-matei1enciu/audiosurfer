#include <led.h> 
#include <util/delay.h> 
#include <avr/io.h>
int main(){
  enableAllLeds();
  lightDownAllLeds();
  for(int i=0;i<4;i++){
    lightUpOneLed(i);
    _delay_ms(500);
  }
}