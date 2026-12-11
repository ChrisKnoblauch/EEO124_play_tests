#include <stdio.h>

int main(void){

    char str_mtx[2][4][10]=
    {
        {"A", "word", "was", "written"},
        {"for", "you", "to", "read"}
    };


    int rows = sizeof(str_mtx)/sizeof(str_mtx[0]);
    int words = sizeof(str_mtx[0])/sizeof(str_mtx[0][0]);

    printf("the string array defined in this program prints as such: \n");
    for(int r=0; r<rows; ++r){
        for(int w=0; w<words; ++w)
            printf("%s ", str_mtx[r][w]);
    }

    return 0;
}