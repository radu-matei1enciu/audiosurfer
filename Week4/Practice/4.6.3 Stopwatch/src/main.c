#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include "display.h"
#include "usart.h"
#include <button.h>
// Global variables
#define MULTIPLE 250
#define MINUTES 60
#define HOURS 3600
int minutes=0;
int hours=0;
int counter=0;
// Enter here your global variables
void initTimer() {
    TCCR2A |= _BV( WGM21 );
    TIMSK2 |= _BV( OCIE2A );  
    OCR2A = 249;
    sei();
}
void startTimer() {
    TCCR2B |= (1 << CS22); // Set CS22 bit
    TCCR2B |= (1 << CS21); // Clear CS21 bit
    TCCR2B &= ~(1 << CS20); // Clear CS20 bit
}
void stopTimer() {
    TCCR2B &= ~(1 << CS22); // Clear CS22 bit
    TCCR2B &= ~(1 << CS21); // Clear CS21 bit
    TCCR2B &= ~(1 << CS20); // Clear CS20 bit
}
void tick() {

}
void writeTimeAndWait(uint8_t minuten, uint8_t seconden, int delay) {
    for (int i = 0; i < delay / 20; i++) {
    writeNumberToSegment(0, minuten);
    _delay_ms(5);
    writeNumberToSegment(1, (seconden/100));
    _delay_ms(5);
    writeNumberToSegment(2, (seconden / 10) % 10);
    _delay_ms(5);
    writeNumberToSegment(3, seconden % 10);
    _delay_ms(5);
  }
}
// This ISR runs every 4 ms
ISR(TIMER2_COMPA_vect) {
    counter++;
    if(counter%MULTIPLE==0){
        if(counter/MULTIPLE%MINUTES==0){
            minutes++;
            if(counter/MULTIPLE%(HOURS)==0){
                hours++;
            }
        }
    }
}
ISR(PCINT1_vect){
    if(buttonPushed(1)){
        startTimer();
    }
    if(buttonPushed(2)){
        stopTimer();
    }
    if(buttonPushed(3)){
        minutes=0;
        hours=0;
        counter=0;
    }
}
int main() {
initUSART();
initDisplay();
printf("Start the stopwatch by pressing button S1, stop by pressing button S2, and reset with S3\n");
initTimer();
enableAllButtons();
enableAllButtonInterrupts();
while (1) {
    writeTimeAndWait(minutes,counter/MULTIPLE,100);
}
return 0;
}