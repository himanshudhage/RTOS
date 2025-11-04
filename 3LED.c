#include "config.h" 
#include "stdlib.h" 
#include <stdio.h> 
 
#define TaskStkLengh 64 //Define the Task0 stack length 
 
OS_STK TaskStk0 [TaskStkLengh]; //Define the Task stack 
OS_STK TaskStk1 [TaskStkLengh]; //Define the Task stack 
OS_STK TaskStk2 [TaskStkLengh]; //Define the Task stack 
 

void Task0(void *pdata); 
void Task1(void *pdata); 
void Task2(void *pdata); 
 
// Required for sending time to serial port 
char buffer[25]; 
 
int main (void) 
{ 
LED_init(); 
 
TargetInit(); 
OSInit (); 
 
OSTaskCreate (Task0,(void *)0, &TaskStk0[TaskStkLengh - 1], 6); 
OSTaskCreate (Task1,(void *)0, &TaskStk1[TaskStkLengh - 1], 7); 
OSTaskCreate (Task2,(void *)0, &TaskStk2[TaskStkLengh - 1], 8); 
OSStart(); 
 
 
return 0; 
 
} 
 
void Task0 (void *pdata) 
{ 
pdata = pdata; /* Dummy data */ 
 
while(1) 
{ 
 
 
LED_on(0); 
OSTimeDly(15); 
LED_off(0); 
OSTimeDly(15); 
 
} 
} 
 
void Task1 (void *pdata) 
{ 
pdata = pdata; /* Dummy data */ 
 
while(1) 
{ 
LED_on(1); 
OSTimeDly(25); 
LED_off(1); 
OSTimeDly(25); 
 
} 
} 

void Task2 (void *pdata) 
{ 
pdata = pdata; /* Dummy data */ 
 
while(1) 
{ 
LED_on(2); 
OSTimeDly(35); 
LED_off(2); 
OSTimeDly(35); 
} 
} 

//port 0   right shift 4    0x00000010
//port 0   right shift 5    0x00000020
//port 0   right shift 6    0x00000040
//port 0   right shift 7    0x00000080


