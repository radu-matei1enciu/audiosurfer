#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <led.h>
#include <button.h>
#include <usart.h>
ISR( PCINT1_vect ){
    if(buttonPushed(1)){
    
            lightUpMultipleLeds(0b00001100);
            _delay_ms(5000);
            lightDownMultipleLeds(0b00001100);
            _delay_ms(5000);
        
    }
    if(buttonPushed(2)){
        blipLed(2,7);
    }
}
int main(){
    initUSART();
    enableAllLeds();
    lightDownAllLeds();
    enableButton(1);
    enableButton(2);
    PCICR|= _BV(PCIE1);
    PCMSK1|=_BV(PC1);
    PCMSK1|=_BV(PC2);
    sei();
    while(1){
        lightUpMultipleLeds(0b00011000);
        _delay_ms(2000);
        lightDownMultipleLeds(0b00011000);
        _delay_ms(2000);
    }
}
/*
    Questions:
    Does LED D1 continue to flash when the ISR has started? Not flash but it keeps it s state. If it was on it stays on.
    Does LED D1 and D2 continue to flash after the ISR has been handled (ie is it over)? Yes.
    If LED D1 and D2 were on before starting the ISR, are they still on after running the ISR?  Only D1 stays on inside the last delay of 5 seconds but then the loop restarts I think.
    If LED D1 and D2 were off before starting the ISR, are they still off after running the ISR?  Yes.
    If LEDs D1 and D2 were on for only 0.5 seconds before starting the ISR, will they keep their status for 1.5 seconds after performing the ISR? No.

    Activate the functionality associated with button S2 after starting the program.
    How does this affect the execution of the program?
    In the same way S1 does.

    Activate the functionality associated with button S2 during the execution of the ISR associated with pressing button S1.
    How does this affect the execution of the program / the ISR?
    Just like S1 affects the main loop.
*/

