.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/bsp/touch
CC = $(CROSS_PREFIX)gcc
AR = $(CROSS_PREFIX)ar
CFLAGS = -Wall -O2 -I$(PROJECT_ROOT)

all: $(BUILD_DIR)/libtouch.a

$(BUILD_DIR)/libtouch.a: touch.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/touch.o touch.c
	$(AR) rcs $@ $(BUILD_DIR)/touch.o
	rm -f $(BUILD_DIR)/touch.o

clean:
	rm -rf $(BUILD_DIR)