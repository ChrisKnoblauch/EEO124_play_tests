
/*Exercise 4: allocate an r x c matrix of ints (int **) with r and c from the user,
fill it with 1..r*c, allocate a c x r matrix filled with the transpose,
print the transpose, then free every block.*/
 
#include <stdio.h>  //printf, scanf
#include <stdlib.h> //malloc, free
 
int main(void){
 
    int r, c; //int r = number of rows, int c = number of columns (set by the user)
    printf("enter rows and columns (r c): "); //prompt for the matrix size
    if(scanf("%d %d", &r, &c) != 2 || r <= 0 || c <= 0){ //need 2 ints read, and both sizes positive
        printf("\t invalid input.\n"); //tell the user what went wrong
        return 1;                      //invalid entry: exit the program
    }
 
    //--- original matrix m: r x c, filled with 1..r*c ---
    int **m = malloc(r * sizeof(int *)); //int **m: heap block of r int* (one address per row); no ints yet
    if(m == NULL) return 1;              //malloc returns NULL if it fails: stop before using m
    for(int i=0; i<r; ++i){              //for each row i of m
        m[i] = malloc(c * sizeof(int));  //int *m[i]: heap block of c ints = row i; its address goes in m[i]
        if(m[i] == NULL) return 1;       //stop if this row could not be allocated
        for(int j=0; j<c; ++j)           //for each column j of row i
            m[i][j] = i*c + j + 1;       //int value: rows before i hold i*c numbers, so row i starts at i*c + 1
    }                                    //after this loop: e.g. 2 x 3 -> 1 2 3 / 4 5 6
 
    //--- transpose matrix t: c x r (rows and columns swapped) ---
    int **t = malloc(c * sizeof(int *)); //int **t: c row pointers, because t has c rows
    if(t == NULL) return 1;              //stop if the pointer array could not be allocated
    for(int i=0; i<c; ++i){              //for each row i of t (= column i of m)
        t[i] = malloc(r * sizeof(int));  //int *t[i]: row i of t holds r ints, because t has r columns
        if(t[i] == NULL) return 1;       //stop if this row could not be allocated
        for(int j=0; j<r; ++j)           //for each column j of t (= row j of m)
            t[i][j] = m[j][i];           //transpose: swap the indexes, so row i of t is column i of m
    }                                    //after this loop: e.g. 1 4 / 2 5 / 3 6
 
    //--- print the transpose ---
    for(int i=0; i<c; ++i){              //t has c rows
        for(int j=0; j<r; ++j)           //each row of t has r values
            printf("%d  ", t[i][j]);     //print one int followed by two spaces
        printf("\n");                    //end the row: each row on its own line
    }
 
    //--- free every block (each row first, then the pointer array) ---
    for(int i=0; i<r; ++i) free(m[i]);   //free the r row blocks of m
    free(m);                             //then m's pointer array (freeing it first would lose the row addresses)
    for(int i=0; i<c; ++i) free(t[i]);   //free the c row blocks of t
    free(t);                             //then t's pointer array: 2 + r + c blocks freed in total
 
    return 0; //0 = normal exit
}
