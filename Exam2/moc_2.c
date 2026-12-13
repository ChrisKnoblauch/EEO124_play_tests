#include <stdio.h>

#define max 11
char seq[max];
int length;

int seq_input();
void print_output();

enum states{s0, s1, s2}; //states to reach pattern
int current_state = s0;  //initialize current state to s0

//states from transistion table//
int next_state[3][2] = 
{
    {s0, s1},
    {s0, s2},
    {s0, s2}
};

//output from transition table//
int output[3][2] =
{
    {0, 0},
    {0, 0},
    {1, 0}
};

int main(void){

    if(seq_input() == -1){
        printf("\nuser input failed\n");
        return 1;
    }

    print_output();

    return 0;
}

//user prompt to inoput sequence//
int seq_input(){
    while(1){
        printf("please input any sequence up to 10 chars containing 1's and zeros: ");
        int i, valid=0;
        char ch;
        for(i=0; i<(max); ++i){
            int c;
            c=scanf("%c", &ch);
            if(c == EOF)
                return -1;
            else if(ch == '\n'){
                valid = 1;
                break; 
            } 
            else if(i>=max){
                int s;
                while((s=getchar()) != '\n' && s != EOF)
                    continue;
                printf("\n too many characters \n");
                break;
            }
            else if(ch != '0' && ch != '1'){
               int s;
                while((s=getchar()) != '\n' && s != EOF)
                    continue;
                printf("\n invalid input \n");
                break; 
            }
            else{
                seq[i] = ch;
            }
        }
        seq[i] = '\0';
        length = i;
        if(valid == 1)
            break;
    }
    return 0;
} 

//print output from FSM given a seuence//
void print_output(){
    current_state = s0;
    for(int i=0; i<length; ++i){
        int bit=seq[i]-'0';
        printf("output%d: %d\n", i+1, output[current_state][bit]);
        current_state = next_state[current_state][bit];
    }
}