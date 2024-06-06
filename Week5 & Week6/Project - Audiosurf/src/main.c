#include <led.h>
#include <buzzer.h>
#include <usart.h>
#include <display.h>
#include <potentiometer.h>
#include <avr/io.h>
#include <button.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdlib.h>
#include <string.h>
//#define TESTING 1//Commenting this will make the buzzer turn on
#if TESTING
    #define playTone(frequency, duration)
#endif
#define FIRSTLEVEL 1
#define LASTLEVEL 1000
#define POT_THRESHOLD 15
#define C6 1046.50  // C6 note frequency
#define E6 1318.51  // E6 note frequency
#define G6 1567.98  // G6 note frequency
#define B6 1975.53  // B6 note frequency

// Define the durations for each note
#define QUARTER_NOTE 500   // Duration of a quarter note (in milliseconds)
#define HALF_NOTE 1000     // Duration of a half note (in milliseconds)
typedef struct{
    float frequency;
    uint16_t duration;
}NOTE;
typedef struct{
    char *name;
    uint16_t length;
    NOTE **notes;
}SONG;
void playNote(NOTE *note){
    if(note->frequency!=0){
        playTone(note->frequency,note->duration);
    }
    _delay_ms(500);
}
void playSong(SONG* song){
    for(int i=0;i<song->length;i++){
        playNote(song->notes[i]);
    }
}
SONG* generateSong(char* name, uint16_t length) {
    // Allocate memory for the SONG struct
    SONG* song = (SONG*)malloc(sizeof(SONG));
    if (song == NULL) {
        return NULL; // Memory allocation failed
    }

    // Set the length of the song
    song->length = length;

    // Allocate memory for the name and copy it
    song->name = (char*)malloc(strlen(name) + 1);
    if (song->name == NULL) {
        free(song); // Free previously allocated memory
        return NULL; // Memory allocation failed
    }
    strcpy(song->name, name);

    // Allocate memory for the array of notes
    song->notes = (NOTE**)malloc(length * sizeof(NOTE*));
    if (song->notes == NULL) {
        free(song->name); // Free previously allocated memory
        free(song);       // Free previously allocated memory
        return NULL;      // Memory allocation failed
    }

    // Define the chorus notes for "Harder, Better, Faster, Stronger"
    NOTE* harder = (NOTE*)malloc(sizeof(NOTE));
    NOTE* better = (NOTE*)malloc(sizeof(NOTE));
    NOTE* faster = (NOTE*)malloc(sizeof(NOTE));
    NOTE* stronger = (NOTE*)malloc(sizeof(NOTE));

    if (harder == NULL || better == NULL || faster == NULL || stronger == NULL) {
        // Free all previously allocated memory
        free(harder);
        free(better);
        free(faster);
        free(stronger);
        free(song->notes);
        free(song->name);
        free(song);
        return NULL; // Memory allocation failed
    }

    harder->frequency = E6;
    harder->duration = 500;
    better->frequency = G6;
    better->duration = 500;
    faster->frequency = B6;
    faster->duration = 500;
    stronger->frequency = C6;
    stronger->duration = 1000;

    // Add the chorus notes to the song
    song->notes[0] = harder;
    song->notes[1] = better;
    song->notes[2] = faster;
    song->notes[3] = stronger;

    return song;
}

int linesPos[]={1,6,6,6};
int spaceshipsLeft=4;
uint16_t level=0;
int counter=0;
void initTimer() {
    TCCR2A |= _BV( WGM21 );
    TIMSK2 |= _BV( OCIE2A );  
    OCR2A = 249;
    sei();
}
void startTimer() {
    TCCR2B &= ~(1 << CS21); // Set CS21 bit for prescaler 64
    TCCR2B |= (1 << CS22); // Clear CS22 bit
    TCCR2B &= ~(1 << CS20); // Clear CS20 bit
}
void stopTimer() {
    TCCR2B &= ~(1 << CS22); // Clear CS22 bit
    TCCR2B &= ~(1 << CS21); // Clear CS21 bit
    TCCR2B &= ~(1 << CS20); // Clear CS20 bit
}
void moveRocks(){
    checkColision();
    for(int i=1;i<3;i++){
        linesPos[i]=linesPos[i+1];
    }
    if(level>LASTLEVEL/3*2){
         linesPos[3]=rand()%3+3;
    }else if(level<=LASTLEVEL/3){
         linesPos[3]=rand()%3;
    }else {
         linesPos[3]=rand()%6;
    }
}
void displayMultipleLines(int lines[]){
  for(int i=0;i<4;i++){
    if(lines[i]>5){
      blankSegment(i);
    }else{
      displayLine(i,lines[i]);
    }
  }
}
void flashLeftmostLine() {
    for (int i = 0; i < 3; i++) {
        for(int i=0;i<2000;i++){
            blankSegment(0);
            displayLine(1,linesPos[1]);
            displayLine(2,linesPos[2]);
            displayLine(3,linesPos[3]);
        }
        for(int i=0;i<2000;i++){
            displayLine(0,linesPos[0]);
            displayLine(1,linesPos[1]);
            displayLine(2,linesPos[2]);
            displayLine(3,linesPos[3]);
        }
    }
}
void checkColision(){
    switch (linesPos[0]) {
        case 0:
            if (linesPos[1] == 0 || linesPos[1] == 3 || linesPos[1] == 5)
               doColision();
            break;
        case 1:
            if (linesPos[1] == 1 || linesPos[1] == 4 || linesPos[1] == 5)
               doColision();
            break;
        case 2:
            if (linesPos[1] == 2 || linesPos[1] == 3 || linesPos[1] == 4)
               doColision();
            break;
    }
}
void doColision(){
        playTone(1046.500,100);
        flashLeftmostLine();
        spaceshipsLeft--;
        lightUpOneLed(spaceshipsLeft);
}
ISR(TIMER2_COMPA_vect) { 
    counter++;
    int interval = 1000 * (1 - (float)(level - 1) / (LASTLEVEL - 1)) + 1;
    if (counter >= interval) {
        counter = 0;
        level++;
        moveRocks();
    }
}
ISR(PCINT1_vect){
    if(buttonPushed(1)){
        linesPos[0]=0;
    }
    if(buttonPushed(2)){
        linesPos[0]=1;
    }
    if(buttonPushed(3)){
        linesPos[0]=2;
    }
}
int main(){
    initUSART();
    printf("Welcome to AudioSurf!!\n");
    printf("In this game you will control a ship and try to avoid the blocks coming towards you (The ship is on the left side of the display and the blocks are coming towards you from the right).\n");
    printf("You will press button 1 to go to lane one ,button 2 for lane 2 and button 3 for lane 3. Everytime you avoid a block the game will be faster\n");
    printf("Also, you have 4 spaceships available. When you crash one spaceship, one LED will light up. When all LEDs are lighted, you have lost.\n");
    printf("At the end, you will see the score you got (the amount of blocks you avoided).\n");
    printf("First, choose a level either by using the potentiometer or by using the leftmost and rightmost buttons. Press the middle button to start. Good luck!!\n");
    initADC();
    initDisplay();
    enableAllButtons();
    enableBuzzer();
    uint16_t firstADC=ADC;
    int randomSeed=0;
    while(buttonReleased(2)==1){
        randomSeed++;
        if(buttonPushed(1)&&level>FIRSTLEVEL){
            level--;
        }else if(buttonPushed(3)&&level<LASTLEVEL){
            level++;
        }else if(ADC-firstADC>POT_THRESHOLD&&level>FIRSTLEVEL){
            level--;
            firstADC=ADC;
        }else if(firstADC-ADC>POT_THRESHOLD&&level<LASTLEVEL){
            level++;
            firstADC=ADC;
        }
        writeNumberAndWait(level, 100);
    }
    srand(randomSeed);
    enableAllButtonInterrupts();
    initTimer();
    startTimer();
    enableAllLeds();
    lightDownAllLeds();
    while(spaceshipsLeft){
        displayMultipleLines(linesPos);  
    }
    stopTimer();
    cli();
    fadeOutAllLeds(1000);
    SONG* song = generateSong("daftPunk", 4);
    if (song != NULL) {
        for(int i=0;i<3;i++){
        playSong(song);
        }
        // Free dynamically allocated memory for the song
        for (int i = 0; i < song->length; i++) {
            if (song->notes[i] != NULL) {
                free(song->notes[i]);
            }
        }
        free(song->notes);
        free(song->name);
        free(song);
    }
    printf("You reached level %d!! Congratulations\n",level);
    _delay_ms(500);
    writeNumberAndWait(level,1000);
}