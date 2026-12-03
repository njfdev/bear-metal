TARGET := bear-metal
SRC := src
INCLUDE := include
BUILD := build
OBJ := $(BUILD)/obj

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	GRUB_PREFIX := x86_64-elf-grub
	QEMU_OS_SPECIFIC_ARGS := -display cocoa,zoom-to-fit=on
else
	GRUB_PREFIX := sudo grub
	QEMU_OS_SPECIFIC_ARGS := -display gtk,zoom-to-fit=on
endif

QEMU := qemu-system-x86_64
QEMU_ARGS := -m 512M -drive if=pflash,format=raw,readonly=on,file="$(BUILD)/OVMF.fd" -vga virtio -monitor stdio $(QEMU_OS_SPECIFIC_ARGS) -no-reboot -no-shutdown -D qemu.log
QEMU_ARGS += -d int,cpu_reset,guest_errors -D $(BUILD)/qemu.log

SRCS := $(shell find $(SRC) -name '*.c')
OBJS := $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(SRCS))
HEADERS := $(wildcard $(INCLUDE)/**/*.h)

CC := clang
CFLAGS := --target=i686-elf -T $(SRC)/linker.ld -ffreestanding -nostdlib -lgcc -O2 -Iinclude


all: $(BUILD)/$(TARGET).iso | $(BUILD) $(OBJ)

run: all | $(BUILD)/OVMF.fd
	$(QEMU) $(QEMU_ARGS) -cdrom $(BUILD)/$(TARGET).iso

$(BUILD)/OVMF.fd:
	# OVMF UEFI bios download
	curl -L -o $(BUILD)/OVMF.fd https://github.com/clearlinux/common/raw/f98964d9b91484006a888db4c3521425a049699b/OVMF.fd

$(BUILD)/$(TARGET).iso: $(OBJS) $(OBJ)/boot.o $(SRC)/bootloader/grub.cfg
	mkdir -p $(BUILD)/iso/boot/grub

	$(CC) $(CFLAGS) $(filter-out %.cfg, $^) -o $(BUILD)/iso/boot/$(TARGET)

	cp $(SRC)/bootloader/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg

	$(GRUB_PREFIX)-mkrescue -o $(BUILD)/$(TARGET).iso $(BUILD)/iso

$(OBJ)/boot.o: $(SRC)/bootloader/boot.asm
	nasm -f elf32 $(SRC)/bootloader/boot.asm -o $(OBJ)/boot.o

$(OBJ)/%.o: $(SRC)/%.c $(HEADERS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): $(BUILD)
	mkdir -p $(OBJ)

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -r $(BUILD)
