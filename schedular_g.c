/* 1. Hardware Pointers for the SysTick Timer */
volatile uint32_t *const SYSTICK_CTRL  = (uint32_t *)0xE000E010;
volatile uint32_t *const SYSTICK_LOAD  = (uint32_t *)0xE000E014;
volatile uint32_t *const SYSTICK_VAL   = (uint32_t *)0xE000E018;

/* 2. Hardware Pointer for the Interrupt Control State Register */
volatile uint32_t *const SCB_ICSR      = (uint32_t *)0xE000ED04;

/* 3. Start the OS */
void os_kernel_start(void) {
    // A. Set the Time Quantum (How long does a task get to run?)
    // Assuming our emulated CPU runs at 3MHz, 30,000 ticks = 10 milliseconds.
    *SYSTICK_LOAD = 30000; 

    // B. Reset the current timer value to 0
    *SYSTICK_VAL = 0;

    // C. Enable the timer, use the CPU clock, and enable the SysTick interrupt (Binary: 111 -> Hex: 0x07)
    *SYSTICK_CTRL = 0x07; 
    
    // D. Start the very first task manually (We will write this assembly function next!)
    // os_start_first_task(); 
}

/* 4. THE SCHEDULER: This function is called AUTOMATICALLY by the hardware! */
void SysTick_Handler(void) {
    // A. The Round Robin Math: Move to the next task in the array, and wrap around to 0 if we hit the end.
    current_task = (current_task + 1) % task_count;

    // B. Trigger the actual Context Switch (PendSV Exception)
    // We do this by writing a '1' to the 28th bit of the SCB_ICSR register
    *SCB_ICSR |= (1 << 28);
}