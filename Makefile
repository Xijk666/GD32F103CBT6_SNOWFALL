PROJECT := GD32F103CBT6_SNOWFALL
CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

DEFINES := -DGD32F10X_MD -DUSE_STDPERIPH_DRIVER
INCLUDES := \
	-ICore/Inc \
	-IDrivers/CMSIS/Include \
	-IDrivers/CMSIS/Device/GD/GD32F10x/Include \
	-IDrivers/GD32F10x_standard_peripheral/Include

CFLAGS := -mcpu=cortex-m3 -mthumb -std=c11 -Os -ffunction-sections -fdata-sections \
	-Wall -Wextra -Wno-unused-parameter $(DEFINES) $(INCLUDES)
LDFLAGS := -mcpu=cortex-m3 -mthumb -TGD32F103CBT6_FLASH.ld \
	-Wl,-Map=$(BUILD_DIR)/$(PROJECT).map -Wl,--gc-sections \
	-specs=nano.specs -specs=nosys.specs

SOURCES := \
	Core/Startup/startup_gd32f103cbt6.c \
	Core/Src/board.c \
	Core/Src/main.c \
	Core/Src/ssd1306.c \
	Core/Src/ssd1306_fonts.c \
	Drivers/CMSIS/Device/GD/GD32F10x/Source/system_gd32f10x.c \
	Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_gpio.c \
	Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_i2c.c \
	Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_misc.c \
	Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_rcu.c \
	Drivers/GD32F10x_standard_peripheral/Source/gd32f10x_timer.c

OBJECTS := $(addprefix $(OBJ_DIR)/,$(SOURCES:.c=.o))

all: $(BUILD_DIR)/$(PROJECT).elf $(BUILD_DIR)/$(PROJECT).hex $(BUILD_DIR)/$(PROJECT).bin
	$(SIZE) $(BUILD_DIR)/$(PROJECT).elf

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(PROJECT).elf: $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) $^ -lm -lc -lnosys -o $@

$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
