#include <avr/io.h>
#define __DELAY_BACKWARD_COMPATIBLE__  
#include <util/delay.h>
#include <led.h>
int main(){
  char string[8]="abdcbad";
  enableAllLeds();
  lightDownAllLeds();
  for(int i=0;i<8;i++){
    switch(string[i]){
      case 'a':lightUpOneLed(0); _delay_ms(500); lightDownOneLed(0);  break;
      case 'b':lightUpOneLed(1); _delay_ms(500); lightDownOneLed(1);  break;
      case 'c':lightUpOneLed(2); _delay_ms(500); lightDownOneLed(2);  break;
      case 'd':lightUpOneLed(3); _delay_ms(500); lightDownOneLed(3);  break;
    }  
    _delay_ms(500);
  }
}