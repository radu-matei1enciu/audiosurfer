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
    PCMSK1|=_BV(PC1+button-1);
    return 1;
}
int disableButtonInterrupt(int button){
    PCMSK1 &= ~_BV(PC1 + button - 1);
    
    // Check if all button interrupts are disabled, then disable the interrupt on PCI level
    if (PCMSK1 == 0) {
        PCICR &= ~_BV(PCIE1);
    }

    return 1;
}

int enableAllButtonInterrupts(){
    PCICR|= _BV(PCIE1);
    PCMSK1|=_BV(PC1);
    PCMSK1|=_BV(PC2);
    PCMSK1|=_BV(PC3);
    return 1;
}

int whatButtonPushed(){
    if (bit_is_clear(PINC, 1)) {
        _delay_us(1000); // Debounce delay
        if (bit_is_clear(PINC, 1)) {
            #ifdef DEBUG           
            printf(" - Button 1 pressed!\n");
            #endif
            return 1;
        }
    }
    if (bit_is_clear(PINC, 2)) {
        _delay_us(1000); // Debounce delay
        if (bit_is_clear(PINC, 2)) {
            #ifdef DEBUG           
            printf(" - Button 2 pressed!\n");
            #endif
            return 2;
        }
    }
    if (bit_is_clear(PINC, 3)) {
        _delay_us(1000); // Debounce delay
        if (bit_is_clear(PINC, 3)) {
            #ifdef DEBUG           
            printf(" - Button 3 pressed!\n");
            #endif
            return 3;
        }
    }
    return 0;
}
void enableAllButtons(){
    DDRC &= ~_BV(1);  
    DDRC &= ~_BV(2);   
    DDRC &= ~_BV(3);    
    PORTC |= _BV(1)|_BV(2)|_BV(3);
}