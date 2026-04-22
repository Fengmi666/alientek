.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/services
CC = $(CROSS_PREFIX)gcc
AR = $(CROSS_PREFIX)ar
CFLAGS = -Wall -O2 -I$(PROJECT_ROOT)

all: $(BUILD_DIR)/libservices.a

$(BUILD_DIR)/libservices.a: sensor_service.c resource_manager.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/sensor_service.o sensor_service.c
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/resource_manager.o resource_manager.c
	$(AR) rcs $@ $(BUILD_DIR)/sensor_service.o $(BUILD_DIR)/resource_manager.o
	rm -f $(BUILD_DIR)/sensor_service.o $(BUILD_DIR)/resource_manager.o

clean:
	rm -rf $(BUILD_DIR)