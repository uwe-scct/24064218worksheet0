
SRC = worksheet1/src

CC = gcc
NASM = nasm
CFLAGS = -m32

PROGRAMS = $(SRC)/task1_2 \
           $(SRC)/task2_1 \
           $(SRC)/task2_2 \
           $(SRC)/task2_3

.PHONY: all clean

all: $(PROGRAMS)

$(SRC)/driver.o: $(SRC)/driver.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRC)/asm_io.o: $(SRC)/asm_io.asm $(SRC)/asm_io.inc
	$(NASM) -I$(SRC)/ -f elf $< -o $@

$(SRC)/%.o: $(SRC)/%.asm $(SRC)/asm_io.inc
	$(NASM) -I$(SRC)/ -f elf $< -o $@

$(SRC)/%: $(SRC)/driver.o $(SRC)/%.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f $(SRC)/*.o $(PROGRAMS)
