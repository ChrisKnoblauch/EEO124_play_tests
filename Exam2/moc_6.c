
/*Exercise 6: findValue returns a pointer to the first element equal to target,
or NULL if it is not present. main uses it to find a value (index printed with
pointer subtraction) and a value that is missing.*/
 
#include <stdio.h> //printf; also defines NULL
 
int *findValue(int *a, int n, int target); //returns int* (address of the match) or NULL
 
int main(void){
 
    int arr[5] = {1, 4, 9, 16, 25}; //int array of 5 squares; 16 is at index 3
 
    int *p = findValue(arr, 5, 16);  //int *p: address of the first 16, or NULL
    if(p != NULL)                    //only use p if a match was found
        printf("find 16 -> index %d\n", (int)(p - arr)); //pointer subtraction: elements between p and the start
    else
        printf("find 16 -> not found\n");
 
    p = findValue(arr, 5, 99);       //99 is not in the array, so p = NULL
    if(p != NULL)
        printf("find 99 -> index %d\n", (int)(p - arr));
    else
        printf("find 99 -> not found\n");
 
    return 0;
}
 
int *findValue(int *a, int n, int target){ //int *a: address of the array's first element; int n: element count
    for(int i=0; i<n; ++i){                //check each element in order
        if(a[i] == target)                 //first match
            return &a[i];                  //return its address (same as a + i), not its value
    }
    return NULL;                           //loop finished with no match
}