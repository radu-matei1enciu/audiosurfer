#include <led.h>
#include <stdlib.h>
#define __DELAY_BACKWARD_COMPATIBLE__  
#include <util/delay.h> 
#include <avr/io.h>
int main(){
  srand(0);
  enableAllLeds();
  lightUpAllLeds();
  // while(1){
  //   int led=rand()%4;
  //   lightUpOneLed(led);
  //   _delay_ms(rand()%900+100);
  //   lightDownOneLed(led);
  // }
}