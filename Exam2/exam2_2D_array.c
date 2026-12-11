#include <stdio.h>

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
    return 0;
}