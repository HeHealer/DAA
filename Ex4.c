//Activity Selection Problem:
#include <stdio.h>
void bubblesort(int start[],int finish[],int n){
    int i,j,temp,tempu;
    for(i=0;i<n-1;i++){
        for(j=0;j<n-i-1;j++){
            if(finish[j]>finish[j+1]){
                temp=finish[j];
                finish[j]=finish[j+1];
                finish[j+1]=temp;
                tempu = start[j];
                start[j] = start[j + 1];
                start[j + 1] = tempu;
            }
        }
    }
}
int main() {
    int start[]  = {1,3,0,5,8,5};
    int finish[] = {6,9,2,9,7,4};
    int n=sizeof(finish)/sizeof(finish[0]);
    bubblesort(start, finish, n);
    printf("Sorted Pairs (Start -> Finish):\n");
    for (int i = 0; i < n; i++) {
        printf("%d -> %d\n", start[i], finish[i]);
    }
    printf("\n");
    printf("Selected Activities: ");
    int last=0; 
    printf("A%d ", last+1);
    for (int i = 1; i < n; i++) {
        if (start[i] >= finish[last]) {
            printf("A%d ", i + 1);
            last= i;
        }
    }
    printf("\n");
}