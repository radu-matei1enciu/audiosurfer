#include <avr/io.h>
#include <stdio.h>
#include <led.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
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
void lightToggleMultipleLeds(uint8_t leds){
    PORTB ^= leds << 1;
}
void dimLed(int lednumber, int percentage, int duration){
    for(int i=0;i<duration;i++){
        _delay_ms(1 - (double) percentage/100);
        lightUpOneLed(lednumber);
        _delay_ms((double)percentage/100);
        lightDownOneLed(lednumber);
    }
}
void fadeInLed(int lednumber, int duration){
    for(int i=0;i<100;i++){
        dimLed(lednumber,i,duration/100);
    }
}
void fadeOutLed(int lednumber, int duration){
    for(int i=99;i>=0;i--){
        dimLed(lednumber,i,duration/100);
    }
}
void blipLed(int lednumber, int blips){
    for(int i=0;i<blips;i++){
  lightUpOneLed(lednumber);
  _delay_ms(500);
  lightDownOneLed(lednumber);
  _delay_ms(500);
 }
}
void blipAllLeds(int blips){
for(int i=0;i<blips;i++){
  lightUpAllLeds();
  _delay_ms(500);
  lightDownAllLeds();
  _delay_ms(500);
 }
}
void blipAllLedsLong(int blips){
    for(int i=0;i<blips;i++){
  lightUpAllLeds();
  _delay_ms(1500);
  lightDownAllLeds();
  _delay_ms(1500);
 }
}
void knightRiderLeds(){
    for(int i = 0; i < 10; i++){
        // Turn on LEDs in sequence
        for(int j = 0; j < NUMBER_OF_LEDS; j++){
            lightUpOneLed(j);
            _delay_ms(100); // Adjust delay as needed for desired speed
            lightDownOneLed(j);
        }
        // Turn off LEDs in reverse sequence
        for(int j = NUMBER_OF_LEDS - 2; j >= 0; j--){
            lightUpOneLed(j);
            _delay_ms(100); // Adjust delay as needed for desired speed
            lightDownOneLed(j);
        }
    }
}