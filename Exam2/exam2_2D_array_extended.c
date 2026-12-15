#include <stdio.h>
#include <stdlib.h> //malloc, free
 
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
    4th matrix: dynamic memory, pointer-to-array style (written by Claude, AI assistant)
    One heap block holds the whole matrix, and m2 is a pointer to rows of 2 ints.
    The column count [2] is part of m2's type, so m2 itself can't grow to 4
    columns. To "resize", a new 3 x 4 block (m4) is allocated, the old values are
    copied to the same [r][c] spots, the new slots are filled, and the old block
    is freed. Each matrix is one block, so each needs exactly one free.
    ----------------------------------------------------------------------*/
    rows = 3;  //int rows: number of rows. sizeof can't measure heap memory
               //(sizeof a pointer is just 8 bytes), so we track the size ourselves
    int i = 1; //int i: counter that supplies the values, starting at 1

    //step 1: allocate the 3 x 2 matrix as one block
    int (*m2)[2] = malloc(rows * sizeof(int[2])); //int (*m2)[2]: pointer to rows of 2 ints.
                                                  //sizeof(int[2]) = one row = 8 bytes, so 3 rows = 24 bytes.
                                                  //the parentheses matter: int *m2[2] would be an array of 2 pointers
    if(m2 == NULL) return 1;                      //malloc returns NULL if the request fails; stop before using it

    //step 2: fill it with the counter
    for(int r=0; r<rows; ++r)                     //one pass per row
        for(int c=0; c<2; ++c)                    //one pass per column (2 columns)
            m2[r][c] = i++;                       //postfix ++: store the current i, THEN add 1 -> 1,2 / 3,4 / 5,6
                                                  //m2[r][c] works like a normal 2D array: the compiler knows
                                                  //each row is 2 ints wide from the [2] in m2's type

    printf("the 4th matrix has %d rows and %d columns \n", rows, 2);
    printf("it is allocated on the heap as one block and filled with a counter: \n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<2; ++c){
            printf("%d ", m2[r][c]);
        }
        printf("\n");                             //each row on its own line
    }

    //step 3: "resize" to 3 x 4 with a new block (realloc can't change the [2] in m2's type)
    int (*m4)[4] = malloc(rows * sizeof(int[4])); //int (*m4)[4]: pointer to rows of 4 ints; 3 rows * 16 bytes = 48 bytes
    if(m4 == NULL){                               //if this fails, m2 is still allocated...
        free(m2);                                 //...so free it before quitting (no leak)
        return 1;
    }
    for(int r=0; r<rows; ++r){
        for(int c=0; c<2; ++c)
            m4[r][c] = m2[r][c];                  //copy each old value to the same [r][c] spot in the new block
        for(int c=2; c<4; ++c)
            m4[r][c] = 10 * i++;                  //new columns 2 and 3 hold garbage until set: store i*10, then add 1
                                                  //-> 70,80 / 90,100 / 110,120
    }
    free(m2);  //the old 3 x 2 block is no longer needed: one block, one free
    m2 = NULL; //its address is now invalid (dangling); NULL prevents accidental reuse

    printf("after resizing, the 4th matrix has %d rows and %d columns: \n", rows, 4);
    for(int r=0; r<rows; ++r){
        for(int c=0; c<4; ++c){
            printf("%d ", m4[r][c]);
        }
        printf("\n");
    }

    //step 4: free the new block (one block, one free)
    free(m4);
    m4 = NULL;

    return 0;
}