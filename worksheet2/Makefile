
NASM = nasm
GCC = gcc
LD = ld
GENISOIMAGE = genisoimage
QEMU = qemu-system-i386

all: os.iso

loader.o: source/loader.asm
	$(NASM) -f elf32 $< -o $@

kernel.o: source/kernel.c drivers/framebuffer.h
	$(GCC) -m32 -ffreestanding -fno-pie -fno-pic \
	-fno-stack-protector -fno-builtin \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-O0 -Wall -Wextra -Idrivers -c $< -o $@

framebuffer.o: drivers/framebuffer.c drivers/framebuffer.h
	$(GCC) -m32 -ffreestanding -fno-pie -fno-pic \
	-fno-stack-protector -fno-builtin \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-O0 -Wall -Wextra -Idrivers -c drivers/framebuffer.c -o framebuffer.o

kernel.elf: loader.o kernel.o framebuffer.o source/link.ld
	$(LD) -m elf_i386 -T source/link.ld \
	-o kernel.elf loader.o kernel.o framebuffer.o

iso/boot/kernel.elf: kernel.elf
	cp kernel.elf iso/boot/kernel.elf

iso/boot/grub/stage2_eltorito:
	mkdir -p iso/boot/grub
	cp /opt/os/stage2_eltorito $@

os.iso: iso/boot/kernel.elf iso/boot/grub/stage2_eltorito iso/boot/grub/menu.lst
	$(GENISOIMAGE) -R \
	-b boot/grub/stage2_eltorito \
	-no-emul-boot \
	-boot-load-size 4 \
	-A os \
	-input-charset utf8 \
	-quiet \
	-boot-info-table \
	-o os.iso \
	iso

.PHONY: all run clean

run: os.iso
	$(QEMU) -display curses \
	-monitor telnet::45455,server,nowait \
	-serial mon:stdio \
	-boot d -cdrom os.iso -m 32 \
	-d cpu -D logQ.txt

clean:
	rm -f loader.o kernel.o framebuffer.o kernel.elf os.iso logQ.txt
	rm -f iso/boot/kernel.elf
