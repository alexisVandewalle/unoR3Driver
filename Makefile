CC=avr-gcc
OBJCOPY=avr-objcopy
OBJDUMP=avr-objdump
MCU_TARGET=atmega328p
OPTIMIZE=-Os
DEFS=-DF_CPU=16000000UL -DLCD_USE_INTERFACE_4B
LIBS=
BUILD_DIR=build
SRC_DIR=src
TEST_DIR=test
INCLUDE_DIR=include

# Override is only needed by avr-lib build system.
override CFLAGS= -g -Wall $(OPTIMIZE) -mmcu=$(MCU_TARGET) $(DEFS) -I $(INCLUDE_DIR)

SRCS=$(wildcard $(SRC_DIR)/*.c)
OBJS=$(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
TESTS=$(wildcard $(TEST_DIR)/*.c)
TESTS_HEX=$(patsubst $(TEST_DIR)/%.c, %.hex, $(TESTS))

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) -o $@ -c $< $(CFLAGS)

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c
	$(CC) -o $@ -c $< $(CFLAGS)

libserial: $(BUILD_DIR)/serial.o
	avr-ar rcs $(BUILD_DIR)/$@.a $<

liblcd: $(BUILD_DIR)/lcd.o
	avr-ar rcs $(BUILD_DIR)/$@.a $<

libadc: $(BUILD_DIR)/adc.o
	avr-ar rcs $(BUILD_DIR)/$@.a $<

libdht11: $(BUILD_DIR)/dht11.o
	avr-ar rcs $(BUILD_DIR)/$@.a $<

%.elf: $(OBJS) $(BUILD_DIR)/%.o
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/$@ $^

%.hex: %.elf 
	$(OBJCOPY) -j .text -j .data -O ihex $(BUILD_DIR)/$< $(BUILD_DIR)/$@

all: $(TESTS_HEX) libserial liblcd libadc libdht11
	rm $(BUILD_DIR)/*.elf $(BUILD_DIR)/*.o
	echo "build targets done"

.PHONY: clean mrproper

clean:
	rm -rf $(BUILD_DIR)/*

mrproper: clean
	rm -rf $(EXEC)

.SECONDARY:
