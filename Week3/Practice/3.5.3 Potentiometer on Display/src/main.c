#include <util/delay.h>
#include <avr/io.h>
#include <display.h>
#include <button.h>
void initADC()
{
    ADMUX |= (1 << REFS0);                                // Set up the reference voltage. We choose 5V as the reference.
    ADMUX &= ~(1 << MUX3  ) & ~(1 << MUX2  ) & ~(1 << MUX1 ) & ~(1 << MUX0 );
                                                          //Set MUX0-3 to zero to read analog input from PC0
                                                          //Default is 0000 so this setting is not really necessary 
    //ADMUX |= 00000001;  //Commenting this line will bring it back to PC0.  
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Determine the sample rate by setting the division factor to 128.
    ADCSRA |= (1 << ADEN);                                // Enable the ADC
    ADCSRA |= (1 << ADATE);                               // Enable ADC Auto Triggering
    ADCSRB = 0;                                                // Set ADC Auto Trigger Source to Free Running Mode (default)
    ADCSRA |= (1 << ADSC);                                // Start the analog-to-digital conversion
}

int main()
{
    enableButton(1);
    enableButton(2);
    enableButton(3);
    initADC();
    uint16_t value = 0;
    initDisplay();
    while (1)
    {
        value = ADC; // Read the result immediately
        for(int i=0;i<10000;i++){
            writeNumber(value);
        }
        _delay_ms(100); // Delay for better readability, adjust as needed
    }

    return 0;
}
/*So if it is setup up for PC1 the button being pressed makes the value smaller by a lot. Pressing the other buttons does affect the value by 1 and the potentiometer does nothing*/