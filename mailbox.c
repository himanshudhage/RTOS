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

// Mailbox and Error variables
OS_EVENT *MyMailBox;
uint8 err;

// Required for sending time to serial port (REMOVED as UART is removed)
// char buffer[25]; 

int main (void)
{
    // Initialize hardware and OS
    LED_init(); // Kept because tasks use LED_on/off
    // UART0_Init(); // REMOVED
    
    // Console output REMOVED:
    
    TargetInit();
    OSInit ();
    
    // Create mail box with no initial message (void*)0
    MyMailBox = OSMboxCreate((void*)0);
    
    // Create Task0 (Priority 6 - higher)
    OSTaskCreate (Task0, (void *)0, &TaskStk0[TaskStkLengh - 1], 6);
    
    // Create Task1 (Priority 7 - lower)
    OSTaskCreate (Task1, (void *)0, &TaskStk1[TaskStkLengh - 1], 7);
    
    // Start the OS scheduler
    OSStart();
    
    return 0;
}

/**********************************************************
** Task0: Mailbox Poster (Sends the message)
**********************************************************/
void Task0 (void *pdata)
{
    unsigned int c;
    // int i; // Removed unused variable
    pdata = pdata; /* Suppress compiler warning */
    
    while(1)
    {
        c = 12; // Message content
        
        // Blink LED 0 to show Task 0 is running
        LED_on(0);
        OSTimeDly(40);
        LED_off(0);
        OSTimeDly(40);
        
        // Post the address of 'c' (the message) to the mailbox
        OSMboxPost(MyMailBox, &c);
        
        // Task 1 will wake up immediately after the post
    }
}

/**********************************************************
** Task1: Mailbox Pender (Receives the message)
**********************************************************/
void Task1 (void *pdata)
{
    unsigned int* ptr;
    int i;
    unsigned int b;
    pdata = pdata; /* Suppress compiler warning */
    
    while(1)
    {
        // Wait indefinitely (timeout = 0) for a message
        ptr = OSMboxPend(MyMailBox, 0, &err);
        
        // Check for error, although timeout=0 makes this unlikely unless deleted
        if (err == OS_NO_ERR) 
        {
            // Dereference the pointer to get the actual data (12)
            b = *ptr;
            
            // Blink LED 1 for a number of times derived from the message (12 - 5 = 7)
            for(i = 0; i < b - 5; i++)
            {
                LED_on(1);
                OSTimeDly(1);
                LED_off(1);
                OSTimeDly(1);
            }
        }
        
        // Note: The mailbox is now empty and Task 1 goes back to pend
    }
}
