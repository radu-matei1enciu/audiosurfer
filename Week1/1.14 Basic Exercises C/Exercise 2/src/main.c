#include <led.h>
#include <util/delay.h> 
#include <avr/io.h>
int main (){
 enableOneLed(0);
 for(int i=0;i<10;i++){
  lightUpOneLed(0);
  _delay_ms(500);
  lightDownOneLed(0);
  _delay_ms(500);
 }
}