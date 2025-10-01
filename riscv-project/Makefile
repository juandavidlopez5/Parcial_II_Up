CC = riscv64-unknown-elf-gcc
AS = riscv64-unknown-elf-as
LD = riscv64-unknown-elf-ld
OBJCOPY = riscv64-unknown-elf-objcopy

CFLAGS = -march=rv32imzicsr -mabi=ilp32 -ffreestanding -nostdlib -O0 -g -I.
ASFLAGS = -march=rv32imzicsr -mabi=ilp32
LDFLAGS = -T linker.ld -melf32lriscv

OBJS = Start.o main.o soc_emu_gpio.o soc_uart.o systimer.o stub_stdlib.o printf.o putchar.o

all: image.elf image.bin

Start.o: Start.S
	$(AS) $(ASFLAGS) $< -o $@

main.o: main.c soc_emu_gpio.h soc_uart.h rv32.h soc_regs.h riscv-csr.h systimer.h rv32_regs.h printf.h
	$(CC) $(CFLAGS) -c $< -o $@

soc_emu_gpio.o: soc_emu_gpio.c soc_emu_gpio.h soc_regs.h rv32.h
	$(CC) $(CFLAGS) -c $< -o $@

soc_uart.o: soc_uart.c soc_uart.h soc_regs.h rv32.h
	$(CC) $(CFLAGS) -c $< -o $@

systimer.o: systimer.c systimer.h rv32_regs.h rv32.h
	$(CC) $(CFLAGS) -c $< -o $@

stub_stdlib.o: stub_stdlib.c
	$(CC) $(CFLAGS) -c $< -o $@

printf.o: printf.c printf.h
	$(CC) $(CFLAGS) -c $< -o $@

putchar.o: putchar.c soc_uart.h
	$(CC) $(CFLAGS) -c $< -o $@

image.elf: $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

image.bin: image.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f *.o image.elf image.bin

run: image.elf
	qemu-system-riscv32 -machine virt -bios none -kernel image.elf -nographic -serial mon:stdio

debug: image.elf
	qemu-system-riscv32 -machine virt -bios none -kernel image.elf -nographic -serial mon:stdio -S -s
