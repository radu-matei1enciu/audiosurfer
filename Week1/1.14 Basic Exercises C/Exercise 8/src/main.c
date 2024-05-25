#include <avr/io.h>
#define __DELAY_BACKWARD_COMPATIBLE__  
#include <util/delay.h>
#include <led.h>
#include <stdlib.h>
int main(){
  srand(0);
  char string[10];
  for(int i=0;i<10;i++){
    switch(rand()%4){
      case 0:string[i]='a';break;
      case 1:string[i]='b';break;
      case 2:string[i]='c';break;
      case 3:string[i]='d';break;
    }
  }
  enableAllLeds();
  for(int i=0;i<8;i++){
    switch(string[i]){
      case 'a': blipAllLeds(1); break;
      case 'b': blipAllLeds(2); break;
      case 'c': blipAllLeds(3); break;
      case 'd': blipAllLeds(4); break;
    }  
    _delay_ms(500);
  }
}