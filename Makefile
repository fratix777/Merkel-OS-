
ARCH = x86_64
CC = x86_64-elf-gcc

CFLAGS = -std=gnu11 -ffreestanding -fno-stack-protector -fno-pic -m64 -mno-red-zone -O2 -Wall -Wextra

LDFLAGS = -T kernel/linker.ld -nostdlib

SRC = kernel/src/main.c
OBJ = $(SRC:.c=.o)

all: kernel.elf

kernel.elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ)

kernel/src/%.o: kernel/src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) kernel.elf
