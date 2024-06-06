#include <avr/io.h>
#include <util/delay.h>
#include <display.h>
int main(){
    initDisplay();
    //writeStringAndWait("BOMB",3000);
    for(int i=0;i<10000;i++){
    writeString("BOMB");
    }
}