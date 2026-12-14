
#include <stdio.h>
#include <stdlib.h> //calloc, realloc, free
 
int matrix_1[3][3];
 
int main(void){
    int matrix[3][2] =
    {
        {0,1},
        {2,3},
        {4,5}
    };
 
    int rows = sizeof(matrix)/sizeof(matrix[2]);
    int cols = sizeof(matrix[0])/sizeof(int);
 
    printf("this 1st matrix has %d rows and %d columns \n", rows, cols);
    printf("and consists of the following values: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix[r][c]);
        }
        printf("\n");
    }
 
    int matrix_0[3][2] = {0};
 
    rows = sizeof(matrix_0)/sizeof(matrix_0[2]);
    cols = sizeof(matrix_0[0])/sizeof(int);
 
    printf("the 2nd matrix has %d rows and %d columns \n", rows, cols);
    printf("it is intialized to zero and consists of the following values: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_0[r][c]);
        }
        printf("\n");
    }
 
    rows = sizeof(matrix_1)/sizeof(matrix_1[2]);
    cols = sizeof(matrix_1[0])/sizeof(int);
 
    printf("the 3nd matrix has %d rows and %d columns \n", rows, cols);
    printf("it is intialized globally with no values. it consists of the following values: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_1[r][c]);
        }
        printf("\n");
    }
 
     /*----------------------------------------------------------------------
    4th matrix: dynamic memory (written by Claude, AI assistant)
    Builds a 3 x 2 matrix on the heap with malloc, fills it with a counter
    (1..6), then grows every row to 4 columns with realloc and fills the
    new slots with the counter times 10. Finally frees every block.
    Layout: int ** = an array of row pointers, where each row is its own
    separate block of ints. Rows can then be resized one at a time without
    disturbing the values in the other rows.
    ----------------------------------------------------------------------*/
    rows = 3; //int rows: number of rows. sizeof can't measure heap memory
              //(sizeof a pointer is just 8 bytes), so we track the size ourselves
    cols = 2; //int cols: number of columns, also tracked by hand
    int i = 1; //int i: counter that supplies the values, starting at 1

    //step 1: the row-pointer array
    int **matrix_2 = malloc(rows * sizeof(int *)); //int **matrix_2: a heap block big enough for 3 addresses
                                                   //(one per row). No ints exist yet, only room for row addresses
    if(matrix_2 == NULL) return 1;                 //malloc returns NULL if the memory request fails;
                                                   //using a NULL pointer would crash, so stop here

    //step 2: allocate each row and fill it
    for(int r=0; r<rows; ++r){                     //one pass per row
        matrix_2[r] = malloc(cols * sizeof(int));  //int *matrix_2[r]: a heap block of 2 ints for row r;
                                                   //malloc returns its address, stored in slot r of the pointer array
        if(matrix_2[r] == NULL) return 1;          //stop if this row's memory could not be reserved
        for(int c=0; c<cols; ++c)                  //one pass per column in row r
            matrix_2[r][c] = i++;                  //postfix ++: store the current i, THEN add 1
                                                   //so the values go 1,2 / 3,4 / 5,6
    }

    //print the original 3 x 2 matrix
    printf("the 4th matrix has %d rows and %d columns \n", rows, cols);
    printf("it is allocated on the heap and filled with a counter: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_2[r][c]); //matrix_2[r] follows the row pointer, [c] picks the int in that row
        }
        printf("\n");                      //each row on its own line
    }

    //step 3: resize every row from 2 to 4 columns
    int new_cols = 4; //int new_cols: the new column count. Rows stay at 3,
                      //so the row-pointer array doesn't change; only each row grows
    for(int r=0; r<rows; ++r){
        int *tmp = realloc(matrix_2[r], new_cols * sizeof(int)); //int *tmp: ask for row r to become 4 ints.
                                                    //realloc keeps the 2 old values and adds 2 new slots
        if(tmp == NULL) return 1;   //on failure realloc returns NULL but does NOT free the old row,
                                    //which is why we use tmp: matrix_2[r] still points to the old row
        matrix_2[r] = tmp;          //success: store the new address (realloc may have moved the row elsewhere)
        for(int c=cols; c<new_cols; ++c)   //only the NEW columns (2 and 3); the old values are already there
            matrix_2[r][c] = 10 * i++;     //new slots hold garbage until set: store i*10, then add 1
                                           //so the new values go 70,80 / 90,100 / 110,120
    }
    cols = new_cols; //update the size only after every row was resized successfully

    //print the resized 3 x 4 matrix
    printf("after realloc the 4th matrix has %d rows and %d columns: \n", rows, cols);
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_2[r][c]);
        }
        printf("\n");
    }

    //step 4: free every block (1 pointer array + 3 rows = 4 blocks)
    for(int r=0; r<rows; ++r) free(matrix_2[r]); //free each row FIRST: their addresses live in matrix_2,
                                                 //so freeing matrix_2 first would lose them (memory leak)
    free(matrix_2);   //then free the row-pointer array itself
    matrix_2 = NULL;  //the freed address is now invalid (dangling); NULL prevents accidental reuse
 
    return 0;
}