CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -g -O0 -Wall -Wextra -nostdlib
LDFLAGS = -T linker.ld -Wl,-Map=blink.map

SRCS    = startup.c main.c
TARGET  = blink.elf

all: $(TARGET)

$(TARGET): $(SRCS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCS)

flash: $(TARGET)
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(TARGET) verify reset exit"

clean:
	rm -f $(TARGET) blink.map

.PHONY: all flash clean
