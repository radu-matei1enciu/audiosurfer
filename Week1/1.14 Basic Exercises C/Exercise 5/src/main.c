#include <led.h>
#include <util/delay.h>
#include <avr/io.h>
int main(){
  int ledArray[9]={0,1,3,2,3,1,2,3,1,2};
  for(int i=0;i<10;i++){
    enableOneLed(ledArray[i]);
    lightUpOneLed(ledArray[i]);
    _delay_ms(500);
    lightDownOneLed(ledArray[i]);
  }
}