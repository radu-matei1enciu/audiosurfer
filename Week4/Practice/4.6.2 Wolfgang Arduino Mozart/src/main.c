#include <avr/io.h>
#include <buzzer.h>
#include <util/delay.h>
#include <stdlib.h>
#include <usart.h>
#include <button.h>
#include <avr/interrupt.h>
#include <string.h>
int StartButtonPressed=0;
int counter=0;
ISR(PCINT1_vect){
    if(buttonPushed(1)){
        StartButtonPressed=1;
    }
}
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
SONG* generateSong(char* name, uint16_t length){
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

    // Seed the random number generator
    srand(counter);

    // Generate random notes
    for (int i = 0; i < length; i++) {
        // Allocate memory for each note
        song->notes[i] = (NOTE*)malloc(sizeof(NOTE));
        if (song->notes[i] == NULL) {
            // Free previously allocated memory
            for (int j = 0; j < i; j++) {
                free(song->notes[j]);
            }
            free(song->notes);
            free(song->name);
            free(song);
            return NULL; // Memory allocation failed
        }
        song->notes[i]->frequency =  rand()%2000;

        // Assign random duration (1000, 500, or 250)
        song->notes[i]->duration = (rand() % 3 == 0) ? 1000 : (rand() % 2 == 0) ? 500 : 250;
    }

    return song;
}
void playSong(SONG* song){
    for(int i=0;i<song->length;i++){
        playNote(song->notes[i]);
    }
}
int main(){
    initUSART();
    enableButton(1);
    enableButtonInterrupt(1);
    sei();
    while(!StartButtonPressed){
        counter++;
    }
    enableBuzzer();
    SONG *song=generateSong("radu",10);
    for(int i=0;i<4;i++){
        playSong(song);
    }
}