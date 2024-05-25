#include <led.h>
#include <avr/io.h>
int main(){
  enableOneLed(0);
  dimLed(0,20,1000); // 20 percent dim light on led 1
  //fadeInLed(0,1000);
}