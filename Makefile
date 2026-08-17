CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
MACH = cortex-m3
# Notice we added -Iinc to tell the compiler where to find our header files
CFLAGS = -c -mcpu=$(MACH) -mthumb -O0 -g -Wall -Iinc 
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=os.map

OBJS = src/main.o src/os_kernel.o src/os_cpu_arm.o

all: final.elf

# Rule to compile C files
src/%.o: src/%.c
	$(CC) $(CFLAGS) -o $@ $^

# Rule to compile Assembly (.s) files
src/%.o: src/%.s
	$(CC) $(CFLAGS) -o $@ $^

# Rule to link everything together
final.elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

# Command to boot the emulator
qemu: final.elf
	qemu-system-arm -M lm3s6965evb -nographic -kernel final.elf

clean:
	rm -rf src/*.o *.elf *.map

# Launch QEMU paused and waiting for GDB connection
qemu-debug: final.elf
	qemu-system-arm -M lm3s6965evb -nographic -kernel final.elf -s -S