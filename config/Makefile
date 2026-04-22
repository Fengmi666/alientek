.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/config
CC = $(CROSS_PREFIX)gcc
AR = $(CROSS_PREFIX)ar
CFLAGS = -Wall -O2 -I$(PROJECT_ROOT)

all: $(BUILD_DIR)/libconfig.a

$(BUILD_DIR)/libconfig.a: config.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/config.o config.c
	$(AR) rcs $@ $(BUILD_DIR)/config.o
	rm -f $(BUILD_DIR)/config.o

clean:
	rm -rf $(BUILD_DIR)