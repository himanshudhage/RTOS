#include "config.h" 
#include "stdlib.h" 
#include <stdio.h> 
 
#define TaskStkLengh 64 // Define the Task stack length 
 
// Define Task stacks for Task 0 and Task 1 only
OS_STK TaskStk0 [TaskStkLengh]; 
OS_STK TaskStk1 [TaskStkLengh]; 
 
// Function prototypes for Task 0 and Task 1 only
void Task0(void *pdata); 
void Task1(void *pdata); 
 
// Removed Mailbox and UART declarations from previous version
 
int main (void) 
{ 
    LED_init(); 
    
    TargetInit(); 
    OSInit (); 
    
    // Create Task0 (Priority 6) 
    OSTaskCreate (Task0, (void *)0, &TaskStk0[TaskStkLengh - 1], 6); 
    
    // Create Task1 (Priority 7) 
    OSTaskCreate (Task1, (void *)0, &TaskStk1[TaskStkLengh - 1], 7); 
    
    // Task 2 creation removed
    
    OSStart(); 
    
    return 0; 
} 
 
/**********************************************************
** Task0: Blinks LED 0 with a 5-tick delay
**********************************************************/
void Task0 (void *pdata) 
{ 
    pdata = pdata; /* Suppress compiler warning */ 
    
    while(1) 
    { 
        LED_on(0); 
        OSTimeDly(5); // 5 clock ticks ON
        LED_off(0); 
        OSTimeDly(5); // 5 clock ticks OFF
    } 
} 
 
/**********************************************************
** Task1: Blinks LED 1 with a 5-tick delay
**********************************************************/
void Task1 (void *pdata) 
{ 
    pdata = pdata; /* Suppress compiler warning */ 
    
    while(1) 
    { 
        LED_on(1); 
        OSTimeDly(5); // 5 clock ticks ON
        LED_off(1); 
        OSTimeDly(5); // 5 clock ticks OFF
    } 
} 

//port 0   right shift 4    0x00000010
//port 0   right shift 5    0x00000020
//port 0   right shift 6    0x00000040
//port 0   right shift 7    0x00000080


