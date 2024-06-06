#include <avr/io.h>
#include <usart.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include <buzzer.h>
//DURATION IS IN MILLISECONDS
#define DURATION 150

//FREQUENCIES OF THE NOTES
#define C5 523.250
#define D5 587.330
#define E5 659.250
#define F5 698.460
#define G5 783.990
#define A5 880.00
#define B5 987.770
#define C6 1046.500

int main()
{
initUSART();
float frequencies[] = { C5, D5, E5, F5, G5, A5, B5, C6 }; //do-re-mi...
enableBuzzer();
for ( int note = 0; note < 8; note++ )
{
  playTone( frequencies[note], DURATION );
  printf( "Period: %d\n", (int) frequencies[ note ] );
  _delay_ms( DURATION ); 
}
return 0;
}

