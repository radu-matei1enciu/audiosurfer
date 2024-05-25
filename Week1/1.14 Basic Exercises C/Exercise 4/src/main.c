#include <led.h>
#define __DELAY_BACKWARD_COMPATIBLE__ 
#include <util/delay.h>
#include <avr/io.h>
int main() {
    enableOneLed(0);
    int time=10;
    while (time<=1000){
        lightUpOneLed(0);
        _delay_ms(time);
        lightDownOneLed(0);
        _delay_ms(500);
        time += 50;
    }
}