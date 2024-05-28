#define MAX 5
#define SEVENFOLD(i) (array[i]=i*7)
#include <usart.h>
void printArray(int array[]){
    printf("Contents of array:\n");
for (int i = 0; i < MAX; i++) {
        printf("%d \n", array[i]);
    }
}
void makeArray(int *array){
    for (int i=1;i<MAX;i++){
        SEVENFOLD(i);
    }
}
int main(){
    initUSART();
    int array[MAX]={0};
    printArray(array);
    makeArray(&array);
    printArray(array);
    return 0;
}