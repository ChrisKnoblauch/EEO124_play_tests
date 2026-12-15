#include <stdio.h>
#include <stdlib.h>

int main(void){
    /*----------------------------------------------------------------------
    4th matrix, pointer-to-array version (written by Claude, AI assistant)
    One block holds the whole matrix. The column count is part of the
    pointer's type, so growing the columns means a new pointer type and
    a new block: allocate 3 x 4, copy the old values, fill the new slots,
    free the old 3 x 2 block.
    ----------------------------------------------------------------------*/
    int rows = 3; //int rows: number of rows, tracked by hand
    int i = 1;    //int i: counter that supplies the values

    int (*m2)[2] = malloc(rows * sizeof(int[2])); //int (*m2)[2]: pointer to rows of 2 ints;
                                                  //one block of 3 * 2 ints = 24 bytes
    if(m2 == NULL) return 1;                      //stop if the request failed
    for(int r=0; r<rows; ++r)
        for(int c=0; c<2; ++c)
            m2[r][c] = i++;                       //1,2 / 3,4 / 5,6

    printf("3 x 2 matrix:\n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<2; ++c)
            printf("%d ", m2[r][c]);
        printf("\n");
    }

    //"resize" to 3 x 4: the [2] is fixed in m2's type, so a new [4] pointer is needed
    int (*m4)[4] = malloc(rows * sizeof(int[4])); //int (*m4)[4]: pointer to rows of 4 ints; 48 bytes
    if(m4 == NULL){
        free(m2);                                 //free the old block before quitting
        return 1;
    }
    for(int r=0; r<rows; ++r){
        for(int c=0; c<2; ++c)
            m4[r][c] = m2[r][c];                  //copy each old value to the same [r][c] spot
        for(int c=2; c<4; ++c)
            m4[r][c] = 10 * i++;                  //new columns: counter * 10 -> 70,80 / 90,100 / 110,120
    }
    free(m2);  //old 3 x 2 block is no longer needed
    m2 = NULL;

    printf("3 x 4 matrix:\n");
    for(int r=0; r<rows; ++r){
        for(int c=0; c<4; ++c)
            printf("%d ", m4[r][c]);
        printf("\n");
    }

    free(m4);  //one block, one free
    m4 = NULL;
    return 0;
}