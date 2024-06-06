#include <button.h>
#include <led.h>
#include <display.h>
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <buzzer.h>
#include <usart.h>
#define ORIGINALFUEL 1500
#define MULTIPLE 250
int tank=0;
int currentSpeed=100;
float gravity=1.622;
int distance=9999;
int fuelReserve = 1500;
int burst=0;
int throttle=0;
int counter=0;
void showParameters()
{   
    writeNumberAndWait(distance,2000);
    if(fuelReserve!=ORIGINALFUEL){
        blipLedSpeed(tank,1,ORIGINALFUEL-fuelReserve);
    }else{
        lightDownOneLed(tank-1);
    }
    currentSpeed+=gravity-burst / 5;
    distance -= currentSpeed;   
}
void recalculateSituation(){
        if(fuelReserve==0){
            tank++;
            fuelReserve=ORIGINALFUEL;
        }
    fuelReserve-=burst;
    currentSpeed+=gravity-burst / 5;
    distance -= currentSpeed; 
}
void initTimer() {
    TCCR2A |= _BV( WGM21 );
    TIMSK2 |= _BV( OCIE2A ); 
    OCR2A = 249;
    sei();
}
void startTimer() {
    TCCR2B |= (1 << CS22); // Set CS22 bit
    TCCR2B |= (1 << CS21); // Set CS21 bit
    TCCR2B &= ~(1 << CS20); // Clear CS20 bit
}
ISR(TIMER2_COMPA_vect) {
    counter++;
    if(counter%MULTIPLE==0){
       recalculateSituation();
    }
}
ISR(PCINT1_vect){
    int timer=counter;
    while(buttonPushed(2)){
        
    }
    burst=(timer-counter)/50;
}
int main(){
    initUSART();
    enableButton(2);
    enableButtonInterrupt(2);
    initTimer();
    startTimer();
    enableAllLeds();
    initDisplay();
    while(distance>3){
        printf("*");
        showParameters();
    }
    if(currentSpeed <= 5){
    printf("You have landed!!!");
    }else{
    printf("You have crashed...");
    }
}