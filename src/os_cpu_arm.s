.syntax unified
.cpu cortex-m3
.thumb

/* Make these variables available to our C code */
.global PendSV_Handler
.global os_start_first_task
.extern current_task
.extern next_task
.extern task_list

.type PendSV_Handler, %function
PendSV_Handler:
    cpsid i 
    
    /* === STEP 1: SAVE THE CURRENT TASK === */
    mrs r0, psp           
    stmdb r0!, {r4-r11}   
    
    /* Save into current_task's TCB */
    ldr r1, =current_task 
    ldr r1, [r1]          
    ldr r2, =task_list    
    lsl r3, r1, #2        
    add r2, r2, r3        
    str r0, [r2]          

    /* === STEP 2: LOAD THE NEXT TASK === */
    ldr r1, =next_task 
    ldr r1, [r1]          
    ldr r2, =task_list    
    lsl r3, r1, #2        
    add r2, r2, r3        
    
    ldr r0, [r2]          
    ldmia r0!, {r4-r11}   
    msr psp, r0           
    
    /* === STEP 3: UPDATE TRACKER === */
    /* current_task = next_task */
    ldr r1, =next_task
    ldr r1, [r1]
    ldr r2, =current_task
    str r1, [r2]

    /* Re-enable interrupts and return */
    cpsie i
    ldr lr, =0xFFFFFFFD
    bx lr

.type os_start_first_task, %function
os_start_first_task:
    /* 1. Grab the forged Stack Pointer for task 0 */
    ldr r0, =task_list
    ldr r0, [r0]        
    
    /* 2. Pop the 8 Software registers we forged (R4-R11) */
    ldmia r0!, {r4-r11} 
    
    /* 3. Tell the CPU to use our stack pointer instead of its default one */ 
    msr psp, r0         
    mov r0, #2
    msr control, r0     
    isb                 
    
    /* 4. We are now running on the Task's stack! Let's pop the Hardware frame */
    pop {r0-r3, r12, lr} /* Pop general purpose registers */
    pop {r1}             /* Pop the Program Counter (the task_code address) into R1 */
    pop {r2}             /* Pop the xPSR status register and throw it away into R2 */
    
    cpsie i              /* Enable hardware interrupts! */
    bx r1                /* Branch directly to the task! */