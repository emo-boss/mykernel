CFLAGS = -std=c99 -ffreestanding -nostdlib -Wall -Wextra -m32
LDFLAGS = -nostdlib -static

all: mykernel.bin

boot.o: boot.s
	nasm -f elf32 boot.s -o boot.o

kernel.o: kernel.c
	gcc -m32 $(CFLAGS) -c kernel.c -o kernel.o

mykernel.bin: boot.o kernel.o
	gcc -m32 -T linker.ld -o mykernel.bin $(LDFLAGS) boot.o kernel.o -lgcc

clean:
	rm -f *.o *.bin *.elf

run: mykernel.bin
	qemu-system-i386 -kernel mykernel.bin -vga std
