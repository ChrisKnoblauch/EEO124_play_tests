/*Exercise 1 — Functions & 2D Arrays (15 points)
A cinema layout is stored in a text file seats.txt as rows of five 0/1 values (1 = taken, 0 = free). Read the
number of rows from the keyboard, read that many rows from the file into a 2D array, then write a function int
fullestRow(int seats[][5], int rows) that returns the index of the row with the most taken seats.
Expected: rows = 3, file {1,0,1,0,1} {1,1,1,1,0} {0,0,1,0,0} -> fullest row = 1*/

#include <stdio.h>

#define S 5
FILE *in;

int R=0, t=1;
int seats[S][S];

int file_in();
void user_prompt();
void write_mtx();
void print_mtx();
void most_full();

int main(void){

    if(file_in() == -1)
        return 1;
    user_prompt();
    write_mtx();
    print_mtx();
    most_full();

    return 0;
}

int file_in(){
    in = fopen("seats.txt", "r");
    if(in == NULL){
        perror("I couldnt open file");
        return -1;
    }
    return 0;
}

void user_prompt(){
    int c;
    while(t==1){
        printf("how many rows in the theatre (up to 5) ?\n");
        if(scanf("%d", &R) == 1 && R > 0 && R <= 5)
            t=0;
        else{
            printf("\t invalid input. \n");
            while((c=getchar()) && c != '\n' && c != EOF)
                continue;
        }
    }
}

void write_mtx(){
    for(int i=0; i<R; ++i){
        for(int j=0; j<S; ++j)
            fscanf(in, "%d ", &seats[i][j]);
    }
    fclose(in);
}

void print_mtx(){
    printf("the first %d of %d rows look like: \n", R, S);
    for(int i=0; i<R; ++i){
        for(int j=0; j<S; ++j)
            printf("%d ", seats[i][j]);
        printf("\n"
        );
    }
}

void most_full(){
    int rows[R];
    for(int i=0; i<R; ++i){
        int count=0;
        for(int j=0; j<S; ++j){
            if(seats[i][j] == 1)
                ++count;
        }  
        rows[i]=count;  
    }

    printf("each row has the follwing qty of seats full: \n");
    for(int i=0; i<R; ++i){
        printf("%d \n", rows[i]);
    }

    int index=0;
    int max=rows[0];
    for(int i=0; i<R-1; ++i){
        if(max<rows[i+1]){
            max=rows[i+1];
            index=(i+1);
        }
    }

    printf("the row index with the most seats full is row %d", index);
}