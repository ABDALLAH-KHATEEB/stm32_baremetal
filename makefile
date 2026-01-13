#=============================================================================
# Makefile for STM32F103C8T6 Bare-Metal Project (Final Corrected Version with Deps)
#=============================================================================

# -----------------------------------------------------------------------------
# 1. Tools and Paths
# -----------------------------------------------------------------------------

TOOLCHAIN_PREFIX = arm-none-eabi-

CC = $(TOOLCHAIN_PREFIX)gcc
LD = $(CC)
OBJCOPY = $(TOOLCHAIN_PREFIX)objcopy
OPENOCD = st-flash

BUILD_DIR = build
SRC_DIR = src
INC_DIR = inc
CONFIG_DIR = config
INC_DRIVERS_DIR = $(INC_DIR)/drivers

TARGET = firmware.elf
TARGET_BIN = $(BUILD_DIR)/firmware.bin

LDSCRIPT = $(CONFIG_DIR)/stm32f103c8tx.ld
STARTUP_FILE = $(CONFIG_DIR)/startup_stm32f103c8tx.s
#========================================================================================





# EXPLAIN PROGRAM HERE..........





#=========================================================================================
# -----------------------------------------------------------------------------
# 2. Source and Object Lists
# -----------------------------------------------------------------------------

C_SOURCES = \
        $(SRC_DIR)/drivers/gpio.c \
        $(SRC_DIR)/drivers/rcc.c \
        $(SRC_DIR)/drivers/system_stm32f1xx.c \
        $(SRC_DIR)/app/main.c

C_OBJECTS   := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/$(SRC_DIR)/%.o,$(C_SOURCES))
ASM_SOURCES := $(STARTUP_FILE)
ASM_OBJECTS := $(patsubst $(CONFIG_DIR)/%.s,$(BUILD_DIR)/$(CONFIG_DIR)/%.o,$(ASM_SOURCES))
DEPS        := $(C_OBJECTS:.o=.d)
OBJECTS     := $(C_OBJECTS) $(ASM_OBJECTS)

# -----------------------------------------------------------------------------
# 3. Flags
# -----------------------------------------------------------------------------

CFLAGS = -Wall -Wextra -std=c11 -mcpu=cortex-m3 -mthumb -g
CFLAGS += -I$(INC_DRIVERS_DIR)
CFLAGS += -MMD -MP -ffunction-sections -fdata-sections
CFLAGS += -fno-common -fmessage-length=0

ASFLAGS = -mcpu=cortex-m3 -mthumb -g

LDFLAGS = -T$(LDSCRIPT) -nostdlib -Wl,--gc-sections
LIBS =

# -----------------------------------------------------------------------------
# 4. Targets
# -----------------------------------------------------------------------------

.PHONY: all clean flash

all: $(BUILD_DIR) $(TARGET_BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/$(SRC_DIR)/drivers
	mkdir -p $(BUILD_DIR)/$(SRC_DIR)/app
	mkdir -p $(BUILD_DIR)/$(CONFIG_DIR)

# -----------------------------------------------------------------------------
# 5. Build Rules
# -----------------------------------------------------------------------------

$(BUILD_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	@echo CC $<
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(CONFIG_DIR)/%.o: $(CONFIG_DIR)/%.s
	@echo AS $<
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET): $(OBJECTS)
	@echo LD $@
	$(LD) $(LDFLAGS) $^ $(LIBS) -o $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf
	@echo OBJCOPY $@
	$(OBJCOPY) -O binary $< $@

# -----------------------------------------------------------------------------
# 6. Flash Target
# -----------------------------------------------------------------------------

flash: $(TARGET_BIN)
	@echo "Flashing $(TARGET_BIN) using st-flash..."
	$(OPENOCD) write $< 0x8000000

# -----------------------------------------------------------------------------
# 7. Clean
# -----------------------------------------------------------------------------

clean:
	@echo "Cleaning Build Files....."
	rm -rf $(BUILD_DIR)

# -----------------------------------------------------------------------------
# 8. Dependencies
# -----------------------------------------------------------------------------

-include $(DEPS)

