//Quick Sort Using DAC:

#include<stdio.h>
void printarray(int a[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", a[i]);
    printf("\n");
}
int partition(int a[],int low,int high,int n){
    int pivot=a[low];
    int i=low;
    for(int j=low+1;j<=high;j++){
        if(a[j]<=pivot){
            i++;
            int temp=a[i];
            a[i]=a[j];
            a[j]=temp;
        }
    }
    int temp=a[i];
    a[i]=a[low];
    a[low]=temp;
    printf("Pivot element placed: %d at index %d\n", a[i], i);
    printf("Array state: ");
    printarray(a, n);
    return i;
}
void quicksortDAC(int a[],int low,int high,int n){
    if(low<high){
        int pivot=partition(a,low,high,n);
        quicksortDAC(a,low,pivot-1,n);
        quicksortDAC(a,pivot+1,high,n);
    }
}
int main(){
    int a[]={5,10,3,6,9,2,11,4};
    int n=sizeof(a)/sizeof(a[0]);
    quicksortDAC(a,0,n-1,n);
    printf("Final Sorted Array: ");
    printarray(a,n);
}

//Merge Sort Using DAC
#include <stdio.h>
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}
int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    mergeSort(arr, 0, n - 1);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
}