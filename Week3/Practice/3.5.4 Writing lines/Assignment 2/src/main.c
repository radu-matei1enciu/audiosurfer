#include <usart.h>
#include <stdlib.h>
#include <string.h>
int spaceused=0;
void writeLinesOnHeap(char sentence []) {
    char *p=(char*)malloc(strlen(sentence)*sizeof(char));
    if(p==NULL){
        return 1;
    }
    strcpy(p,sentence);
    spaceused+=strlen(sentence);
    printf("\"%s\" is on heap\n",sentence);
    free(p);
}
int main(){
    initUSART();
    char sentence[]="I'm not allowed to speak in class.";
    for(int i=0;i<100;i++){
        writeLinesOnHeap(sentence);
        printf("%d: %s\n%d bytes are now used on the heap\n",i+1,sentence,spaceused);
    }
}