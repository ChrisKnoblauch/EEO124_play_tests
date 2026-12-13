
#include <stdio.h>
#define size 100

//in-stack function protocalls//
int     is_empty_in();
int     is_full_in();
int     top_in();
void    reset_in();
void    push_in(int value);
int     pop_in();
int     enqueue_in(int value);
void    dequeue_in();

//out-stack function protocalls//
int     is_empty_out();
int     is_full_out();
int     top_out();
void    reset_out();
void    push_out(int value);
int     pop_out();

//queue function protocalls//
int     enqueue_out(int value);
void    dequeue_out();
int     queue_empty();

//global variables//
static int  stack_in[size];
static int stack_out[size];
static int top_idx_in  = -1;
static int top_idx_out = -1;

int main(void){

    return 0;
}

int is_empty_in(){
    if(top_idx_in == -1)
        return 1;
    else
        return 0;
}

int is_empty_out(){
    if(top_idx_out == -1)
        return 1;
    else
        return 0;
}

int is_full_in(){
    if(top_idx_in == (size-1))
        return 1;
    else
        return 0;
}

int is_full_out(){
    if(top_idx_out == (size-1))
        return 1;
    else
        return 0;
}

int top_in(){
    if(is_empty_in())
        return -1;
    else
        return stack_in[top_idx_in];
}

int top_in(){
    if(is_empty_in())
        return -1;
    else
        return stack_in[top_idx_in];
}

void reset_in(){
    top_idx_in = -1;
}

void reset_out(){
    top_idx_out = -1;
}

void push_in(int value){
    if(! is_full_in())
        stack_in[++top_idx_in] = value;
}

void push_out(int value){
    if(! is_full_out())
        stack_in[++top_idx_out] = value;
}

int pop_in(){
    if(is_empty_in())
        return -1;
    else
        return stack_in[top_idx_in --];
}

int pop_out(){
    if(is_empty_out())
        return -1;
    else
        return stack_out[top_idx_out --];
}

int enqueue_out(int value){

}

void dequeue_out(){

}

int queue_empty(){

}