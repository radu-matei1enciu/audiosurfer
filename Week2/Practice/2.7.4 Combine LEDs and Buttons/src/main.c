#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <led.h>
#include <button.h>
#include <usart.h>
ISR( PCINT1_vect ){
    printf("Interrupt found");
    uint8_t leds=0b00000000;
    if(buttonPushed(1)){
        leds |= 0b00000010;
    }
    if(buttonPushed(2)){
        leds |= 0b00000100;
    }    
    if(buttonPushed(3)){
        leds |= 0b00001000;
    }     
    lightToggleMultipleLeds(leds);   
}
int main(){
    initUSART();
    enableAllLeds();
    lightDownAllLeds();
    enableButton(1);
    enableButton(2);
    enableButton(3);
    enableAllButtonInterrupts();
    sei();
    while(1){
        blipLed(3,2);
    }
}