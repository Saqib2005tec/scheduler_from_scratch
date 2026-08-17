#include "os_kernel.h"
#include <stdint.h>

/* Hardware pointer to print to QEMU terminal */
volatile uint32_t *const UART0_DR = (uint32_t *)0x4000C000;

void print_char(char c) {
    *UART0_DR = c;
}

void delay(void) {
    for (volatile int i = 0; i < 100000; i++);
}

/* --- THE USER TASKS --- */
void task1(void) {
    while(1) {
        print_char('1');
        // delay();
    }
}

void task2(void) {
    while(1) {
        print_char('2');
        // delay();
    }
}

void task3(void) {
    while(1) {
        print_char('3');
        // delay();
    }
}

void task4(void) {
    while(1) {
        print_char('4');
        // delay();
    }
}



/* --- APPLICATION ENTRY --- */
int main(void) {
    // 1. Give the tasks to the OS
    os_task_create(task1);
    os_task_create(task2);
    os_task_create(task3);
    os_task_create(task4);

    // 2. Start the OS (This function never returns)
    os_kernel_start();

    // 3. Trap
    while(1); 
    return 0;
}