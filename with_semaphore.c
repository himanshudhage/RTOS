#include "config.h"
#include "stdlib.h"
#include <stdio.h>

// Define the Task stack length
#define TaskStkLengh 64

// Define Task stacks
OS_STK TaskStk0 [TaskStkLengh];
OS_STK TaskStk1 [TaskStkLengh];

// Function prototypes
void Task0(void *pdata);
void Task1(void *pdata);

// Semaphore and Error variables
OS_EVENT *MySem;
unsigned char err;

int main (void)
{
    // LED_init(); // REMOVED
    // lcd_init(); // REMOVED
    UART0_Init();
    
    // Initializing the Console Output
    UART0_SendData("\n\r****************************");
    UART0_SendData("\n\r*Program for semaphore demo*");
    UART0_SendData("\n\r****************************\n\r");
    
    TargetInit();
    OSInit ();
    
    // Create the semaphore with an initial count of 1 (a mutex)
    MySem = OSSemCreate(1);
    
    // Create Task0 (Priority 6 - higher priority)
    OSTaskCreate (Task0, (void *)0, &TaskStk0[TaskStkLengh - 1], 6);
    
    // Create Task1 (Priority 7 - lower priority)
    OSTaskCreate (Task1, (void *)0, &TaskStk1[TaskStkLengh - 1], 7);
    
    OSStart();
    
    return 0;
}

void Task0 (void *pdata)
{
    int i;
    pdata = pdata; /* Dummy data */
    
    while(1)
    {
        UART0_SendData("\n\r[Task 0] WAITING for Semaphore");
        
        // Wait for the semaphore
        OSSemPend(MySem, 0, &err);
        
        UART0_SendData("\n\r[Task 0] *** ACQUIRED Semaphore ***");
        
        // --- Critical Section Start ---
        // Simulate holding the resource for 15 cycles
        for(i = 0; i < 15; i++)
        {
            // LED_on(0); // REMOVED
            OSTimeDly(10);
            // LED_off(0); // REMOVED
            OSTimeDly(10);
        }
        // --- Critical Section End ---
        
        // Release the semaphore
        UART0_SendData("\n\r[Task 0] RELEASED Semaphore\n\r");
        OSSemPost(MySem);
    }
}

void Task1 (void *pdata)
{
    int i;
    pdata = pdata; /* Dummy data */
    
    while (1)
    {
        UART0_SendData("\n\r[Task 1] WAITING for Semaphore");
        
        // Wait for the semaphore
        OSSemPend(MySem, 0, &err);
        
        UART0_SendData("\n\r[Task 1] *** ACQUIRED Semaphore ***");
        
        // --- Critical Section Start ---
        // Simulate holding the resource for 15 cycles
        for(i = 0; i < 15; i++)
        {
            // LED_on(1); // REMOVED
            OSTimeDly(10);
            // LED_off(1); // REMOVED
            OSTimeDly(10);
        }
        // --- Critical Section End ---
        
        // Release the semaphore
        UART0_SendData("\n\r[Task 1] RELEASED Semaphore\n\r");
        OSSemPost(MySem);
    }
}