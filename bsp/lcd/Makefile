.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/bsp/lcd
CC = $(CROSS_PREFIX)gcc
AR = $(CROSS_PREFIX)ar
CFLAGS = -Wall -O2 -I$(PROJECT_ROOT) -I$(PROJECT_ROOT)/bsp/lcd -I$(FREETYPE_INC_DIR)
LDFLAGS = -L$(FREETYPE_LIB_DIR) -lfreetype

all: $(BUILD_DIR)/liblcd.a

$(BUILD_DIR)/liblcd.a: lcd.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/lcd.o lcd.c
	$(AR) rcs $@ $(BUILD_DIR)/lcd.o
	rm -f $(BUILD_DIR)/lcd.o

clean:
	rm -rf $(BUILD_DIR)