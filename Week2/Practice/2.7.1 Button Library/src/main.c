#include<button.h>
#include<usart.h>
#include<avr/io.h>
#include <util/delay.h>
int main(void) {
    initUSART();
    enableButton(1); // Enable button on pin PC1
    enableButton(2);

    while (1) {
        if (buttonPushed(1)) {
            // Handle button pressed
        }

        if (buttonReleased(1)) {
            // Handle button released
        }

        _delay_ms(100); // Main loop delay
        if (buttonPushed(2)) {
            // Handle button pressed
        }

        if (buttonReleased(2)) {
            // Handle button released
        }
        _delay_ms(100);

    }

    return 0;
}