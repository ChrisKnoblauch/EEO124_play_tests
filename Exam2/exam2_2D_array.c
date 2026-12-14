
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
 
    //4th matrix: dynamic 3 x 2 filled with a counter, then resized to 3 x 4
    rows = 3; //sizeof can't measure heap memory, so the size is kept in rows and cols
    cols = 2;
    int i = 1; //int counter for the values
 
    int **matrix_2 = malloc(rows * sizeof(int *)); //int **: 3 row pointers
    if(matrix_2 == NULL) return 1;
    for(int r=0; r<rows; ++r){
        matrix_2[r] = malloc(cols * sizeof(int));  //int *: row r, 2 ints
        if(matrix_2[r] == NULL) return 1;
        for(int c=0; c<cols; ++c)
            matrix_2[r][c] = i++;                  //store i, then add 1: 1..6
    }
 
    printf("the 4th matrix has %d rows and %d columns \n", rows, cols);
    printf("it is allocated on the heap and filled with a counter: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_2[r][c]);
        }
        printf("\n");
    }
 
    int new_cols = 4; //resize to 3 x 4: same 3 rows, so each row grows on its own
    for(int r=0; r<rows; ++r){
        int *tmp = realloc(matrix_2[r], new_cols * sizeof(int)); //grow row r to 4 ints; old values kept
        if(tmp == NULL) return 1;
        matrix_2[r] = tmp;                                       //realloc may move the row
        for(int c=cols; c<new_cols; ++c)
            matrix_2[r][c] = 10 * i++;                           //new slots: counter * 10
    }
    cols = new_cols; //update the size only after every row was resized
 
    printf("after realloc the 4th matrix has %d rows and %d columns: \n", rows, cols);
    for(int r=0; r<rows; ++r){
        for(int c=0; c<cols; ++c){
            printf("%d ", matrix_2[r][c]);
        }
        printf("\n");
    }
 
    for(int r=0; r<rows; ++r) free(matrix_2[r]); //free each row, then the pointer array
    free(matrix_2);
    matrix_2 = NULL;
 
    return 0;
}