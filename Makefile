CC = arm-none-eabi-gcc
GDB = arm-none-eabi-gdb
CFLAGS = -Wall -Wextra -Werror \
		 -mcpu=cortex-m4 -mthumb \
		 -D__MSP432E401Y__ \
		 -I/home/joseph/ti/simplelink_msp432e4_sdk_4_20_00_12/source \
		 -I/home/joseph/ti/simplelink_msp432e4_sdk_4_20_00_12/source/third_party/CMSIS/Include
DEBUG ?= 0
ifeq ($(DEBUG), 1)
	CFLAGS += -g -O0
else
	CFLAGS += -O3
endif
LDFLAGS = -T msp432e401y.lds \
		 -nostartfiles
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = program.elf


all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

%.o: %.c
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
	rm -f $(OBJS) $(TARGET)
