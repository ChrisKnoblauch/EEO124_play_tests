#include <stdio.h>

typedef struct{
    int h;
    int m;
    int s;
}time;

time t1 = {10, 59, 50};
time t2 = {00, 00, 20};


time addTime(time a, time b); //returns struct of type time, takes two paramaters of type time
void AddTime(time *a, time *b, time *result);

int main(void){
    
    //by value
    printf("\t adding time by passing and returning structs by value:\n");

    time result = addTime(t1, t2); //function call by value

    printf("times t1 + t2 = ");

    printf("%02d:%02d:%02d + %02d:%02d:%02d = %02d:%02d:%02d (hours, minutes, & seconds in a day).\n", 
            t1.h, t1.m, t1.s, t2.h, t2.m, t2.s, 
            result.h, result.m, result.s);
    printf("\n");


    //by reference
    printf("\t adding time by passing and returning structs by reference:\n");

    time R; //variable to receive time result
    AddTime(&t1, &t2, &R); //function call by reference

    printf("times t1 + t2 = ");

    printf("%02d:%02d:%02d + %02d:%02d:%02d = %02d:%02d:%02d (hours, minutes, & seconds in a day).\n", 
            t1.h, t1.m, t1.s, t2.h, t2.m, t2.s, 
            R.h, R.m, R.s);
    printf("\n");
    
    return 0;
}


time addTime(time a, time b){ //takes two structs by value and returns one struct of type time
    time R = {0};
    int total = a.h*3600 + a.m*60 + a.s
            +b.h*3600 + b.m*60 + b.s; //convert each time into total seconds and add 

    R.h = total/3600; //total hours is total sec/qty seconds in an hr
            if(R.h > 23) //if total hours pass 23
                R.h %= 24; //modulo assign (24): wrap hours into 0–23 (remainder after dividing by 24)

    R.m = (total%3600)/60; //left over of division by 3600 divided by 60 will give minutes

    R.s = total%60; //remainder of division by 60 will give seconds
    
    return R;
}


void AddTime(time *a, time *b, time *r){ //takes three structs by reference, result is written through the pointer
    
    int total = (*a).h*3600 + (*a).m*60 + (*a).s
            +(*b).h*3600 + (*b).m*60 + (*b).s; //convert each time into total seconds and add 

    (*r).h = total/3600; //total hours is total sec/qty seconds in an hr
            if((*r).h > 23) //if total hours pass 23
                (*r).h %= 24; //modulo assign (24): wrap hours into 0–23 (remainder after dividing by 24)

    (*r).m = (total%3600)/60; //left over of division by 3600 divided by 60 will give minutes

    (*r).s = total%60; //remainder of division by 60 will give seconds

}