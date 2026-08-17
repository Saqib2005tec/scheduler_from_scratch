#include <stdint.h>

/* 1. Define the stack size for each task (in 32-bit words) */
#define STACK_SIZE 100 
#define MAX_TASKS  3

/* 2. The Task Control Block (TCB) */
typedef struct {
    uint32_t *sp;       /* The saved Stack Pointer for this task */
} TCB_t;

/* 3. OS Memory Allocation (The Stacks and TCBs) */
TCB_t    task_list[MAX_TASKS];              /* Array of our 3 tasks */
uint32_t task_stacks[MAX_TASKS][STACK_SIZE];/* 2D Array acting as RAM for task stacks */

/* 4. Scheduler Tracking Variables */
volatile uint32_t current_task = 0;         /* Which task is currently running? */
volatile uint32_t task_count = 0;           /* How many tasks have we created? */

/* A dummy function to catch tasks that accidentally return */
void os_task_exit(void) {
    while(1); // Tasks should run forever! If they return, trap them here.
}

/* The function to register a new task */
void os_task_create(void (*task_code)(void)) {
    // 1. Prevent overflow if we try to create too many tasks
    if (task_count >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached!\n");
        return; 
    }

    // 2. Find the top of the allocated RAM for this specific task
    // (ARM stacks grow downwards, so we start at the very end of the array)
    uint32_t *stack_top = &task_stacks[task_count][STACK_SIZE];

    // 3. We need to reserve 16 slots (32-bits each) to hold the CPU's 16 core registers
    stack_top -= 16;

    // 4. Forge the Hardware Exception Frame (The 8 registers popped automatically by the CPU)
    stack_top[15] = 0x01000000;          /* xPSR: The Program Status Register */
    stack_top[14] = (uint32_t)task_code; /* PC (Program Counter): The starting address of our task */
    stack_top[13] = (uint32_t)os_task_exit; /* LR (Link Register): Where to go if the task returns */
    stack_top[12] = 0;                   /* R12: General purpose */
    stack_top[11] = 0;                   /* R3:  General purpose */
    stack_top[10] = 0;                   /* R2:  General purpose */
    stack_top[9]  = 0;                   /* R1:  General purpose */
    stack_top[8]  = 0;                   /* R0:  Often used to pass arguments to the task */

    // 5. Forge the Software Frame (The 8 registers we will pop manually in assembly later)
    stack_top[7] = 0; /* R11 */
    stack_top[6] = 0; /* R10 */
    stack_top[5] = 0; /* R9  */
    stack_top[4] = 0; /* R8  */
    stack_top[3] = 0; /* R7  */
    stack_top[2] = 0; /* R6  */
    stack_top[1] = 0; /* R5  */
    stack_top[0] = 0; /* R4  */

    // 6. Save this perfectly prepared Stack Pointer into the task's Control Block
    task_list[task_count].sp = stack_top;
    
    // 7. Increment the total number of tasks
    task_count++;
}