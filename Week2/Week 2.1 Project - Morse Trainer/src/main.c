#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <led.h>
#include <button.h>
#include <usart.h>
#include <string.h> 
int correctOption;
int score=0;
 // Define the Morse code array
    int morseArray[36][6] = {
        {1, 1, 1, 1, 1, -1},     // 0: -----
        {0, 1, 1, 1, 1, -1},     // 1: .----
        {0, 0, 1, 1, 1, -1},     // 2: ..---
        {0, 0, 0, 1, 1, -1},     // 3: ...--
        {0, 0, 0, 0, 1, -1},     // 4: ....-
        {0, 0, 0, 0, 0, -1},     // 5: .....
        {1, 0, 0, 0, 0, -1},     // 6: -....
        {1, 1, 0, 0, 0, -1},     // 7: --...
        {1, 1, 1, 0, 0, -1},     // 8: ---..
        {1, 1, 1, 1, 0, -1},     // 9: ----.
        {0, 1, -1, -1, -1, -1},  // A: .-
        {1, 0, 0, 0, -1, -1},    // B: -...
        {1, 0, 1, 0, -1, -1},    // C: -.-.
        {1, 0, 0, -1, -1, -1},   // D: -..
        {0, -1, -1, -1, -1, -1}, // E: .
        {0, 0, 1, 0, -1, -1},    // F: ..-.
        {1, 1, 0, -1, -1, -1},   // G: --.
        {0, 0, 0, 0, -1, -1},    // H: ....
        {0, 0, -1, -1, -1, -1},  // I: ..
        {0, 1, 1, 1, -1, -1},    // J: .---
        {1, 0, 1, -1, -1, -1},   // K: -.-
        {0, 1, 0, 0, -1, -1},    // L: .-..
        {1, 1, -1, -1, -1, -1},  // M: --
        {1, 0, -1, -1, -1, -1},  // N: -.
        {1, 1, 1, -1, -1, -1},   // O: ---
        {0, 1, 1, 0, -1, -1},    // P: .--.
        {1, 1, 0, 1, -1, -1},    // Q: --.-
        {0, 1, 0, -1, -1, -1},   // R: .-.
        {0, 0, 0, -1, -1, -1},   // S: ...
        {1, -1, -1, -1, -1, -1}, // T: -
        {0, 0, 1, -1, -1, -1},   // U: ..-
        {0, 0, 0, 1, -1, -1},    // V: ...-
        {0, 1, 1, -1, -1, -1},   // W: .--
        {1, 0, 0, 1, -1, -1},    // X: -..-
        {1, 0, 1, 1, -1, -1},    // Y: -.--
        {1, 1, 0, 0, -1, -1}     // Z: --
    };
void wordCoder(char word[]){
    for(int i=0;i<strlen(word)-1;i++){
        int characterid;
        if(word[i]>47&&word[i]<58){
            characterid=word[i]-48;
        }else{
            if(word[i]>64&&word[i]<91){
            characterid=word[i]-55;
            }else{
                if(word[i]>96&&word[i]<123){
                characterid=word[i]-87;
                }
            }
        }
        int j=0;
        while(lightUpDotOrDash(morseArray[characterid][j++])) {
            // Loop through the Morse code
        }
        _delay_ms(2000);
    }
}
int lightUpDotOrDash(int element){
    switch(element){
        case 0:{
            blipAllLeds(1); return 1;
        }
        case 1:{
            blipAllLedsSpeed(1,1500); return 1;
        }
        default:{
            return 0;
        }
    }
}

ISR(PCINT1_vect){
    if(buttonPushed(1)){
        checkAnswer(1); return;
    }
    if(buttonPushed(2)){
       checkAnswer(2); return;
    }
    if(buttonPushed(3)){ checkAnswer(3); return;
    }
}

void checkAnswer(int answer){
    if(answer==1&&correctOption==1){
        printf("You were right it was ");score++;
    }else{
    if(answer==2&&correctOption==2){
      printf("You were right it was ");score++;
    }else{
    if(answer==3&&correctOption==3){
    printf("You were right it was ");score++;
    }else{
    printf("You were wrong... it was ");}}}
}
int main(){
    // Initialize hardware and peripherals
    initUSART();
    enableAllLeds();
    _delay_ms(1000);
    lightDownOneLed(3);
    _delay_ms(1000);
    lightDownOneLed(2);
    _delay_ms(1000);
    lightDownOneLed(1);
    _delay_ms(1000);
    lightDownOneLed(0);
    srand(0);
    enableButton(1);
    enableButton(2);
    enableButton(3);
    enableAllButtonInterrupts();
    sei();
    // Start the application
    for(int i = 0; i < 5; i++){
        int characterNumber = rand() % 36;
        int j = 0;
        char character = (characterNumber > 9) ? characterNumber + 55 : characterNumber+48;
        while(lightUpDotOrDash(morseArray[characterNumber][j++])) {
            // Loop through the Morse code
        }
        
        printf("Which character was it?\n");
        
        correctOption = rand() % 3+1;
        _delay_ms(1000);
        switch(correctOption){
            case 1:
                printf("1: %c\n2: A\n3: 8\n", character);
                break;
            case 2:
                printf("1: C\n2: %c\n3: G\n", character);         
                break;
            case 3:
                printf("1: H\n2: 0\n3: %c\n", character);
                break;
        }
        
        // Wait for button press (blocking wait for simplicity)
        while(!buttonPushed(1) && !buttonPushed(2) && !buttonPushed(3)) {
            _delay_ms(100);
        }
        printf("%c\nYour score is %d/5\n",character,score);
        
        _delay_ms(2000);  // Delay for next iteration to give time for observation
    }
    //I made a function for the knightrider since I might use it for the main project
    knightRiderLeds();
    //I m going to use the wordCoder function to continue the dance
    char word[]={'C','y','a'};
    wordCoder(word);
    return 0;
}
