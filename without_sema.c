#include "config.h"
#include "stdlib.h"
#include <stdio.h>

#define TaskStkLengh 64 // Define Task stack length

// Define Task stacks
OS_STK TaskStk0 [TaskStkLengh];
OS_STK TaskStk1 [TaskStkLengh];

// Function prototypes
void Task0(void *pdata);
void Task1(void *pdata);

OS_EVENT *MySem;
unsigned char err;

int main (void)
{
    // Initialize hardware and OS
    // LED_init(); // Kept if TargetInit requires it, but removed from tasks
    UART0_Init();
    
    TargetInit();
    OSInit ();
    
    // Create the semaphore with an initial count of 1
    MySem = OSSemCreate(1);
    
    // Create Task0 (Priority 6 - higher)
    OSTaskCreate (Task0, (void *)0, &TaskStk0[TaskStkLengh - 1], 6);
    
    // Create Task1 (Priority 7 - lower)
    OSTaskCreate (Task1, (void *)0, &TaskStk1[TaskStkLengh - 1], 7);
    
    // Start the OS scheduler
    OSStart();
    
    return 0;
}

void Task0 (void *pdata)
{
    pdata = pdata; /* Suppress compiler warning */
    
    while(1)
    {
        // Uncomment pend and post to see semaphores in action
        // OSSemPend(MySem, 0, &err); 
        
        UART0_SendData ("**** In Task 0\n");
        OSTimeDly(4);
        UART0_SendData ("**** Task 0 Completed\r");
        
        // OSSemPost(MySem);
    }
}

void Task1 (void *pdata)
{
    pdata = pdata; /* Suppress compiler warning */
    
    while (1)
    {
        // Uncomment pend and post to see semaphores in action
        // OSSemPend(MySem, 0, &err);
        
        OSTimeDly(4);
        UART0_SendData ("%%%% In Task 1...\n");
        OSTimeDly(4);
        UART0_SendData ("%%%% Task 1 Completed");
        
        // OSSemPost(MySem);
    }
}
