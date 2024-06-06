#include <avr/io.h>
#include <util/delay.h>
#include <display.h>
int main(){
    initDisplay();
    for(int i=1;i<10;i++){
        writeNumberAndWait(i%10*1000+(i+1)%10*100+(i+2)%10*10+(i+3)%10,1000);
        if(i==9){i=0;}
    }
}