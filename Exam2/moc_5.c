#include <stdio.h>

typedef struct{
    int h;
    int m;
    int s;
}time;

time t1, t2; //time t1 & t2 are globals, their memory is reserved once when the program starts, and stays for the whole program.

//function prototypes//
int get_time(time *t); //prompts user for a time. returns 0 = valid, 1 = invalid
time addTime(time a, time b); //returns struct of type time, takes two paramaters of type time
void AddTime(time *a, time *b, time *result); //takes three structs by reference, result is written through the pointer


int main(void){
    
    //&t1 and &t2 are the addresses of that memory. Nothing new is created...
    if(get_time(&t1) == 1) //time t1 filled by reference
        return 1;          //invalid entry: exit program
    if(get_time(&t2) == 1) //time t2 filled by reference
        return 1;

    //by value
        printf("\n\t adding time by passing and returning structs by value:\n");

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

/* Memory: get_time allocates no structs; the only structs it touches are t1 and t2. Because they 
are globals, their memory is reserved once when the program starts: three ints (12 bytes) each in 
the fixed data area, where they stay for the whole program. When main calls get_time(&t1) or 
get_time(&t2), it isn't creating anything new; it passes the address of that struct's existing memory. 
The parameter time *t is a new local variable on the stack, but it is only a pointer (usually 8 bytes) 
that receives a copy of that address; the struct itself is never copied. Inside the function, *t follows 
the address back to t1 (first call) or t2 (second call), and (*t).h, (*t).m, and (*t).s are that struct's 
fields at offsets 0, 4, and 8 bytes from its start, so scanf writes directly into t1's or t2's memory. When 
get_time returns, the pointer t is discarded, but t1 and t2 keep the values written into them. */

int get_time(time *t){ //int return (0 = valid, 1 = invalid); t is a time* holding the caller's struct address (e.g. &t1)
    printf("enter a time as hr:min:sec (e.g. 10:59:50): "); //prompts user for the expected format
    if(scanf("%d:%d:%d", &(*t).h, &(*t).m, &(*t).s) == 3 //read 3 ints separated by literal ':' into the caller's struct; scanf returns int count of values stored, 3 = all read
       && (*t).h >= 0 && (*t).h <= 23  //only checked if all 3 were read (&& stops at first false): hours 0-23
       && (*t).m >= 0 && (*t).m <= 59  //minutes 0-59
       && (*t).s >= 0 && (*t).s <= 59) //seconds 0-59
        return 0;                      //all checks passed: values already stored in caller's struct through t, report success
    printf("\t invalid input.\n");     //reached only if any check failed
    return 1;                          //report failure; main sees 1 and exits
}