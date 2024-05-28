#include <util/delay.h>
#include <avr/io.h>
#include "usart.h"
#include "button.h"

void enableButton(int button) {
    DDRC &= ~_BV(button);   // Set the button pin as input
    PORTC |= _BV(button);   // Enable pull-up resistor
}

int buttonPushed(int button) {
    if (bit_is_clear(PINC, button)) {
        _delay_us(1000); // Debounce delay
        if (bit_is_clear(PINC, button)) {
            printf(" - Button %d pressed!\n", button);
            return 1;
        }
    }
    return 0;
}

int buttonReleased(int button) {
    if (!bit_is_clear(PINC, button)) {
        _delay_us(1000); // Debounce delay
        if (!bit_is_clear(PINC, button)) {
            printf(" - Button %d released!\n", button);
            return 1;
        }
    }
    return 0;
}
