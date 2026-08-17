#include "os_kernel.h"
#include <stdint.h>

#define STACK_SIZE 100 
#define MAX_TASKS  4

typedef struct {
    uint32_t *sp;
} TCB_t;

TCB_t    task_list[MAX_TASKS];
uint32_t task_stacks[MAX_TASKS][STACK_SIZE];

volatile uint32_t current_task = 0;
volatile uint32_t next_task    = 0; /* Add this! */
volatile uint32_t task_count   = 0;

/* Assembly functions we will write in os_cpu_arm.s */
extern void os_start_first_task(void);
extern void PendSV_Handler(void);

void os_task_exit(void) {
    while(1);
}

void os_task_create(void (*task_code)(void)) {
    if (task_count >= MAX_TASKS) return; 

    uint32_t *stack_top = &task_stacks[task_count][STACK_SIZE];
    stack_top -= 16; /* Carve out 16 slots */

    /* Hardware Frame */
    stack_top[15] = 0x01000000;          /* xPSR */
    stack_top[14] = (uint32_t)task_code; /* PC */
    stack_top[13] = (uint32_t)os_task_exit; /* LR */
    stack_top[12] = 0; /* R12 */
    stack_top[11] = 0; /* R3 */
    stack_top[10] = 0; /* R2 */
    stack_top[9]  = 0; /* R1 */
    stack_top[8]  = 0; /* R0 */

    /* Software Frame */
    stack_top[7] = 0; /* R11 */
    stack_top[6] = 0; /* R10 */
    stack_top[5] = 0; /* R9  */
    stack_top[4] = 0; /* R8  */
    stack_top[3] = 0; /* R7  */
    stack_top[2] = 0; /* R6  */
    stack_top[1] = 0; /* R5  */
    stack_top[0] = 0; /* R4  */

    task_list[task_count].sp = stack_top;
    task_count++;
}

/* Hardware SysTick Timers */
volatile uint32_t *const SYSTICK_CTRL  = (uint32_t *)0xE000E010;
volatile uint32_t *const SYSTICK_LOAD  = (uint32_t *)0xE000E014;
volatile uint32_t *const SYSTICK_VAL   = (uint32_t *)0xE000E018;
volatile uint32_t *const SCB_ICSR      = (uint32_t *)0xE000ED04;

void os_kernel_start(void) {
    *SYSTICK_LOAD = 100000; 
    *SYSTICK_VAL  = 0;
    *SYSTICK_CTRL = 0x07; 
    
    os_start_first_task(); 
}

void SysTick_Handler(void) {
    next_task = (current_task + 1) % task_count;    
    *SCB_ICSR |= (1 << 28); /* Trigger PendSV to perform the physical swap */
}

/* --- THE BOOTLOADER (VECTOR TABLE) --- */
extern int main(void);

__attribute__((section(".isr_vector")))
void (*const vector_table[])(void) = {
    (void (*)(void))0x20010000, /* 0: Top of RAM (Stack Pointer) */
    (void (*)(void))main,       /* 1: Reset Handler */
    0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 2-10: Faults / Reserved */
    0, 0, 0,                    /* 11-13: SVCall / Reserved */
    PendSV_Handler,             /* 14: The Context Switcher! */
    SysTick_Handler             /* 15: The Time Quantum Heartbeat! */
};