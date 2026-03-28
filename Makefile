CC = arm-none-eabi-gcc
CFLAGS = -Wall -Wextra -O0 \
		 -mcpu=cortex-m4 -mthumb \
		 -D__MSP432E401Y__ \
		 -I/home/joseph/ti/simplelink_msp432e4_sdk_4_20_00_12/source \
		 -I/home/joseph/ti/simplelink_msp432e4_sdk_4_20_00_12/source/third_party/CMSIS/Include
LDFLAGS = -T msp432e401y.lds \
		 -nostartfiles
SRCS = main.c \
	   gpio.c \
	   timer.c \
	   startup_msp432e401y_gcc.c \
	   system_msp432e401y.c
OBJS = $(SRCS:.c=.o)
TARGET = program.elf


all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

flash:
	openocd -f interface/xds110.cfg \
		-f target/ti_msp432.cfg \
		-c "program $(TARGET) verify reset exit"

clean:
	rm -f $(OBJS) $(TARGET)
