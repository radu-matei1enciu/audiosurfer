#include <avr/io.h>
#include <stdio.h>
#include <led.h>
#define NUMBER_OF_LEDS 4 

void enableOneLed(int lednumber){
    if ( lednumber < 0 || lednumber > NUMBER_OF_LEDS-1 ) return;
    DDRB |= ( 1 << ( PB2 + lednumber ));
}
void lightUpOneLed(int lednumber){
    if ( lednumber < 0 || lednumber > NUMBER_OF_LEDS-1 ) return;
    PORTB &= ~( 1 << ( PB2 + lednumber ));
}
void lightDownOneLed(int lednumber){
     if ( lednumber < 0 || lednumber > 3 ) return;
     PORTB |= ( 1 << ( PB2 + lednumber )); 
}
void enableAllLeds (){
    DDRB = 0b00111100;
}
void lightUpAllLeds (){
    PORTB = 0b00000000;
}
void lightDownAllLeds (){
    PORTB = 0b00111100;
}
void enableMultipleLeds(uint8_t leds){
    DDRB |= leds << 1;
}
void lightUpMultipleLeds (uint8_t leds){
    PORTB &= ~(leds << 1);
}
void lightDownMultipleLeds (uint8_t leds){
    PORTB |= leds << 1;
}
void lightToggleOneLed(int lednumber){
    if ( lednumber < 0 || lednumber > 3 ) return;
    PORTB ^= ( 1 << ( PB2 + lednumber )); 
}
void dimLed(int lednumber, int precentage, int duration){
    
}