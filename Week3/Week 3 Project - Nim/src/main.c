#include <display.h>
#include <button.h>
#include <usart.h>
#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include <string.h>
#define MINNUMBER 1

int stop = 1;
int matches = 1;
char turn[10];

int *turnMatches;
int *remainingMatches;
char **turnPlayer;
int turnCount = 0;
int maxTurns = 10;
int maxNumber;

void initADC() {
    ADMUX |= (1 << REFS0);                                
    ADMUX &= ~(1 << MUX3) & ~(1 << MUX2) & ~(1 << MUX1) & ~(1 << MUX0); 
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) ;//| (1 << ADPS0);
    ADCSRA |= (1 << ADEN);
    ADCSRA |= (1 << ADATE);
    ADCSRB = 0;
    ADCSRA |= (1 << ADSC);
}

ISR(PCINT1_vect) {
    if (buttonPushed(1) && matches > MINNUMBER) {
        matches--;
    }
    if (buttonPushed(2)) {
        stop = 0;
        if (strcmp(turn, "Computer") == 0) {
            strcpy(turn, "Player");
        } else {
            strcpy(turn, "Computer");
        }
    }
    if (buttonPushed(3) && matches < maxNumber) {
        matches++;
    }
}

void displayMatchesAndTurn(int blips, char *turn, int remainingMatches) {
    int flashingTurn = blips * 100;
    while (blips > 0) {
        writeNumberToSegment(0, remainingMatches / 10);
        _delay_ms(5);
        writeNumberToSegment(1, remainingMatches % 10);
        _delay_ms(5);
        if ((flashingTurn / 50) % 2 == 0) {
            writeCharToSegment(3, turn[0]);
        } else {
            writeCharToSegment(3, ' ');
        }
        _delay_ms(5);
        flashingTurn--;
        if (flashingTurn % 100 == 0) {
            blips--;
        }
    }
}

void logTurn(int matchesTaken, int remaining, char *player) {
    if (turnCount >= maxTurns) {
        maxTurns *= 2;
        turnMatches = realloc(turnMatches, maxTurns * sizeof(int));
        remainingMatches = realloc(remainingMatches, maxTurns * sizeof(int));
        turnPlayer = realloc(turnPlayer, maxTurns * sizeof(char *));
        if (turnMatches == NULL || remainingMatches == NULL || turnPlayer == NULL) {
            writeStringAndWait("MEM_ERR", 1000);
            while (1);
        }
    }
    turnMatches[turnCount] = matchesTaken;
    remainingMatches[turnCount] = remaining;
    turnPlayer[turnCount] = malloc(10 * sizeof(char));
    strcpy(turnPlayer[turnCount], player);
    turnCount++;
}

void printGameLog() {
    for (int i = 0; i < turnCount; i++) {
        printf("Turn %d: %s took %d match(es), %d remaining\n", i + 1, turnPlayer[i], turnMatches[i], remainingMatches[i]);
        free(turnPlayer[i]);
    }
    free(turnPlayer);
    free(turnMatches);
    free(remainingMatches);
}

void setStartAndMaxValues(uint16_t adcValue, int *startNumber, int *maxNumber) {
    *startNumber = 21 + (adcValue % 79);
    *maxNumber = 3 + (adcValue % 7);
    if (*maxNumber == *startNumber / 5) {
        *maxNumber = (*maxNumber % 7) + 3;
    }
}

int main() {
    initADC();
    initUSART();
    enableAllButtons();
    uint16_t value = 0;
    initDisplay();
    
    turnMatches = calloc(maxTurns, sizeof(int));
    remainingMatches = calloc(maxTurns, sizeof(int));
    turnPlayer = calloc(maxTurns, sizeof(char *));
    if (turnMatches == NULL || remainingMatches == NULL || turnPlayer == NULL) {
        writeStringAndWait("MEM_ERR", 1000);
        while (1);
    }

    while (buttonReleased(1)) {
        value = ADC; 
        writeNumberAndWait(value, 100);
    }
    
    int startNumber;
    setStartAndMaxValues(value, &startNumber, &maxNumber);

    srand(value);
    strcpy(turn, (value % 2 == 0) ? "Player" : "Computer");
    int remainingMatchesCount = startNumber;
    enableButtonInterrupt(2);
    sei();
    
    while (remainingMatchesCount > 1) {
        displayMatchesAndTurn(1, turn, remainingMatchesCount);
        if (strcmp(turn, "Player") == 0) {
            enableButtonInterrupt(1);
            enableButtonInterrupt(3);
        } else {
            disableButtonInterrupt(1);
            disableButtonInterrupt(3);
            matches = (remainingMatchesCount - 1) % (maxNumber + 1);
            if (matches == 0) {
                matches = rand() % maxNumber + 1;
            }
        }
        stop = 1;
        while (stop) {
            writeNumberToSegment(0, matches);
            _delay_ms(100);
        }
        remainingMatchesCount -= matches;
        logTurn(matches, remainingMatchesCount, turn);
    }
    
    cli();
    _delay_ms(500);
    if (strcmp(turn, "Computer") == 0) {
        writeStringAndWait("PWON", 1000);
    } else {
        writeStringAndWait("CWON", 1000);
    }
    
    printGameLog();
    while (1);
}
