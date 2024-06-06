#include <buzzer.h>
#include <potentiometer.h>
#include <display.h>
#include <button.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#define MAX_ADC_VALUE 1023  // Maximum ADC value
int playing=0;
ISR( PCINT1_vect ){
    if(buttonPushed(1)){
        if(playing==0){
            playing=1;
        }else{
            playing=0;
        }
    }
}
int main(){
    initADC();
    enableButton(1);
    enableButtonInterrupt(1);
    sei();
    uint16_t value = 0;
    initDisplay();
    while (1)
    {
        value = ADC; // Read the result immediately
        if(playing==1){
            writeCharToSegment(3,' ');
            enableBuzzer();
            playTone((float)value,500);
            disableBuzzer();
        }else{
            writeNumberAndWait(value,1000);
        }
    }
}