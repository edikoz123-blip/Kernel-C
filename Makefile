ARCH ?= riscv64
EXENAME := krnl
EXE := elf
BIN := bin
OBJ := o
SYM := sym
DIS := dis
BUILD_DIR := build
CC := $(CROSS_COMPILE)gcc
AS := $(CROSS_COMPILE)as
LD := $(CROSS_COMPILE)ld
OBJDUMP := $(CROSS_COMPILE)objdump
OBJCOPY := $(CROSS_COMPILE)objcopy
DU := du
INC_DIR := core/include
OBJECTS := $(BUILD_DIR)/boot.$(OBJ) \
			$(BUILD_DIR)/init.$(OBJ) \
			$(BUILD_DIR)/ns16550.$(OBJ)
CFLAGS := -ffreestanding -nostdlib -nostdinc -ansi -g3
ASFLAGS :=
LDFLAGS := -nostdlib

ifeq ($(ARCH), riscv64)
	CFLAGS += -mcmodel=medany -D_ARCH_RISCV_64_
	LDFLAGS += -T core/arch/$(ARCH)/link.ld
endif

all: $(OBJECTS) link
$(BUILD_DIR)/boot.$(OBJ): core/arch/$(ARCH)/boot.S
	$(AS) -I $(INC_DIR) $(ASFLAGS) $^ -o $@
$(BUILD_DIR)/init.$(OBJ): core/krnl/init.c
	$(CC) -I $(INC_DIR) $(CFLAGS) -c $^ -o $@
$(BUILD_DIR)/ns16550.$(OBJ): drivers/serial/ns16550.c
	$(CC) -I $(INC_DIR) $(CFLAGS) -c $^ -o $@
link: core/arch/$(ARCH)/link.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o $(BUILD_DIR)/$(EXENAME).$(EXE)
	$(OBJCOPY) -O binary $(BUILD_DIR)/$(EXENAME).$(EXE) $(BUILD_DIR)/$(EXENAME).$(BIN)
	$(OBJDUMP) -t $(BUILD_DIR)/$(EXENAME).$(EXE) > $(BUILD_DIR)/$(EXENAME).$(SYM)
	$(OBJDUMP) -d -S $(BUILD_DIR)/$(EXENAME).$(EXE) > $(BUILD_DIR)/$(EXENAME).$(DIS)
	@echo Kernel ready: $(shell $(DU) $(BUILD_DIR)/$(EXENAME).$(BIN) -b)
clean:
	rm $(BUILD_DIR)/*
