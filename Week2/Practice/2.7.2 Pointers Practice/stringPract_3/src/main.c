#include <string.h>
#include <usart.h>
#define MAX 7
void printFirstLetters(char (*names)[10]){
    printf("First letters are : ");
    for(int i=0;i<MAX;i++){
        printf("%c", names[i][0]);
    }
    printf("\n");
}
void printLastLetters(char (*names)[10]){
    printf("Last letters are : ");
    for(int i=0;i<MAX;i++){
        printf("%c", names[i][strlen(names[i])-1]);
    }
    printf("\n");
}
char* searchShortestNames(char (*names)[10]){
    int min=10;
    char* shortestName=names[0];
     for(int i=0;i<MAX;i++){
        if(strlen(names[i])<min){
            min=strlen(names[i]);
            strcpy(shortestName,names[i]);
        }
    }
    return shortestName;
}
int main(){
    initUSART();
    char names[MAX][10]={"Martin","Andreea","Vesela","Ivan","Aleks","David","Raluca"};
    printFirstLetters(names);
    printLastLetters(names);
    char* smallest = searchShortestNames(names);
    printf("Shortest = %s",smallest);
}