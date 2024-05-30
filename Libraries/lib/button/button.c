#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "usart.h"
#include "button.h"
// #define DEBUG             //if this line is uncommented, debug info will be printed
void enableButton(int button) {
    DDRC &= ~_BV(button);   // Set the button pin as input
    PORTC |= _BV(button);   // Enable pull-up resistor
}

int buttonPushed(int button) {
    if (bit_is_clear(PINC, button)) {
        _delay_us(1000); // Debounce delay
        if (bit_is_clear(PINC, button)) {
            #ifdef DEBUG           
            printf(" - Button %d pressed!\n", button);
            #endif
            return 1;
        }
    }
    return 0;
}

int buttonReleased(int button) {
    if (!bit_is_clear(PINC, button)) {
        _delay_us(1000); // Debounce delay
        if (!bit_is_clear(PINC, button)) {
            #ifdef DEBUG           
            printf(" - Button %d released!\n", button);
            #endif
            return 1;
        }
    }
    return 0;
}

int enableButtonInterrupt(int button){
    PCICR|= _BV(PCIE1);
    PCMSK1|=_BV(PC1);
    return 1;
}

int enableAllButtonInterrupts(){
    PCICR|= _BV(PCIE1);
    PCMSK1|=_BV(PC1);
    PCMSK1|=_BV(PC2);
    PCMSK1|=_BV(PC3);
    return 1;
}