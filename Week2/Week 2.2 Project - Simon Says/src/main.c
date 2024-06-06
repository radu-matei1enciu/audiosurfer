#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <led.h>
#include <button.h>
#include <usart.h>
#define DELAY 1000

int StartButtonPressed=0;
int counter=0;
ISR(PCINT1_vect){
    if(buttonPushed(1)){
        StartButtonPressed=1;
    }
}
void generatePuzzle(uint8_t array[],int length){
    for(int i=0;i<length;i++){
        array[i]=rand()%3+1;
    }
}
void printPuzzle(uint8_t array[],int length){
    printf("[");
    for(int i=0;i<length-1;i++){
        printf("%d ",array[i]);
    }
    printf("%d]\n",array[length-1]);
}
void playPuzzle(uint8_t array[],int length){
    // printf("Here we go\n");
    for(int i=0;i<length;i++){
        blipLed(array[i]-1,1);
        _delay_ms(DELAY);
    }
}
int readInput(uint8_t array[],int length){
    int series=1;
    for(int i=0;i<length;i++){
        uint8_t button=0;
        while(button==0){
            button=whatButtonPushed();
            printf("%d\n",button);
        }
        printf("You pressed button %d, ",button);
        if(button!=array[i]){
            printf("wrong!\n");
            series=0;
        }else{ printf("correct!\n");}
        while (button != 0) {  // Loop until the button is released
            button = whatButtonPushed();
        }
    }
    return series;
}
int main(){
    initUSART();
    enableAllLeds();
    lightDownAllLeds();
    enableButton(1);
    enableButton(2);
    enableButton(3);
    enableAllButtonInterrupts();
    sei();
    printf("Press button 1 to start the game!\n");
    while(!StartButtonPressed){
        blipLedSpeed(3,1,100);
        counter++;
    }
    srand(counter);
    uint8_t array[10];
    generatePuzzle(array,10);
    printPuzzle(array,10);
    for(int i=1;i<=10;i++){
        _delay_ms(DELAY);
        playPuzzle(array,i);
        int answer=readInput(array,i);
        if(answer==0){
            printf("Wrong, the correct pattern was ");printPuzzle(array,i);return 0;
        }
        if(i<10){
            printf("Correct, we go to level %d\n",i);
        }
    }
    printf("Congratulations, you are the Simon Master!");
}