/*Author: C. Knoblauch, 12/13/2026, AI assisted.
This program implements a fully functioning non-modular queue based on two
stacks. A simple demonstration in main shows dequeue, enqueue, and queue_empty*/

#include <stdio.h>
#define size 100

//in-stack function protocalls//
int     is_empty_in();
int     is_full_in();
int     top_in();
void    reset_in();
void    push_in(int value);
int     pop_in();

//out-stack function protocalls//
int     is_empty_out();
int     is_full_out();
int     top_out();
void    reset_out();
void    push_out(int value);
int     pop_out();

//queue function protocalls//
void    enqueue(int value);
int     dequeue();
int     queue_fr();
int     queue_empty();
int     queue_full();
void    queue_reset();
int     queue_size();

//global variables//
int   stack_in[size];
int  stack_out[size];
int top_idx_in  = -1;
int top_idx_out = -1;

int main(void){

    for(int i=1; i<4; ++i)
        enqueue(i);
    
    printf("%d ", dequeue());

    enqueue(4);

    while(! queue_empty())
        printf("%d ", dequeue());
    

    return 0;
}

//stack function definitions//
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

int top_out(){
    if(is_empty_out())
        return -1;
    else
        return stack_out[top_idx_out];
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
        stack_out[++top_idx_out] = value;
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

//queue function definitions//
void enqueue(int value){
    push_in(value);
}

int dequeue(){
    if(is_empty_out()){
        while(!is_empty_in())
            push_out(pop_in());
    }
    int found = -1;
    if(!is_empty_out()){
        found=pop_out();
    }
    return found;
}

int queue_empty(){
    if(is_empty_out() && is_empty_in())
        return 1;
    else
        return 0;
}

int queue_fr(){
    if(is_empty_out()){
        while(!is_empty_in())
            push_out(pop_in());
    }
    return top_out();
}

int queue_full(){
    if(is_full_in())
        return 1;
    else
        return 0;
}

void queue_reset(){
    reset_in();
    reset_out();
}

int queue_size(){
    int count = top_idx_in+top_idx_out+2;
    return count;
}