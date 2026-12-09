CC = arm-none-eabi-gcc
GDB = arm-none-eabi-gdb
CFLAGS = -Wall -Wextra -Werror \
		 -mcpu=cortex-m4 -mthumb \
		 -D__MSP432E401Y__ \
		 -Iinclude \
		 -Ivendor \
		 -Ivendor/third_party/CMSIS/Include
DEBUG ?= 0
ifeq ($(DEBUG), 1)
	CFLAGS += -g -O0
else
	CFLAGS += -O3
endif
LDFLAGS = -T platform/msp432e401y/linker/msp432e401y.lds \
		 -mcpu=cortex-m4 -mthumb \
		 -nostartfiles
SRCS = $(shell find examples src platform -name '*.c')
OBJS = $(SRCS:%.c=build/%.o)
TARGET = build/program.elf

.PHONY: all

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $^ -o $@

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

openocd:
	openocd -f interface/xds110.cfg \
		-f target/ti_msp432.cfg

gdb:
	$(GDB) $(TARGET)

flash:
	openocd -f interface/xds110.cfg \
		-f target/ti_msp432.cfg \
		-c "program $(TARGET) verify reset exit"

clean:
	rm -rf build/*
