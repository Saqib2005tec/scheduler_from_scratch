#ifndef OS_KERNEL_H
#define OS_KERNEL_H

/* Public OS functions that the user application is allowed to call */
void os_task_create(void (*task_code)(void));
void os_kernel_start(void);

#endif