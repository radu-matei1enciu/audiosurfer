#include <led.h>
#define __DELAY_BACKWARD_COMPATIBLE__  
#include <util/delay.h>
#include <avr/io.h>
#define ARRAY_SIZE 20
int main(){
  int ledArray[ARRAY_SIZE];
  enableOneLed(0);
  for(int i=10,j=0;i<1000;i+=50,j++){
    ledArray[j]=i;
  }
  for(int i=0;i<ARRAY_SIZE;i++){
    lightUpOneLed(0);
    _delay_ms(ledArray[i]);
    lightDownOneLed(0);
    _delay_ms(500);
  }
}