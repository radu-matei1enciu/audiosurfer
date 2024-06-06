#include <usart.h>
int main(){
    initUSART();
    for(int i=0;i<100;i++){
        printf("%d: I am not allowed to speak in class.\n",i+1);
    }
}