.PHONY: all clean libs app

PROJECT_ROOT := $(shell pwd)
CROSS_PREFIX ?= arm-linux-gnueabihf-
CC = $(CROSS_PREFIX)gcc
AR = $(CROSS_PREFIX)ar
CFLAGS = -Wall -O2 -I$(PROJECT_ROOT) -I$(PROJECT_ROOT)/app -I$(PROJECT_ROOT)/bsp -I$(PROJECT_ROOT)/config -I$(FREETYPE_INC_DIR)
LDFLAGS = -lrt -L$(FREETYPE_LIB_DIR) -lfreetype -lm

BUILD_DIR = $(PROJECT_ROOT)/build
APP_DIR = $(PROJECT_ROOT)/app
BSP_DIR = $(PROJECT_ROOT)/bsp
CONFIG_DIR = $(PROJECT_ROOT)/config
SERVICES_DIR = $(PROJECT_ROOT)/services

export PROJECT_ROOT CROSS_PREFIX FREETYPE_INC_DIR FREETYPE_LIB_DIR

all: libs app
	@echo "Installing..."
	sudo cp $(BUILD_DIR)/car_terminal ~/linux/nfs/rootfs/app/

libs:
	@echo "Building libraries..."
	$(MAKE) -C $(CONFIG_DIR)
	$(MAKE) -C $(BSP_DIR)/lcd
	$(MAKE) -C $(BSP_DIR)/touch
	$(MAKE) -C $(SERVICES_DIR)
	$(MAKE) -C $(APP_DIR)/ui

app: libs
	@echo "Building application..."
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/car_terminal $(APP_DIR)/main.c $(APP_DIR)/app.c -L$(BUILD_DIR)/config -lconfig -L$(BUILD_DIR)/bsp/lcd -llcd -L$(BUILD_DIR)/bsp/touch -ltouch -L$(BUILD_DIR)/services -lservices -L$(BUILD_DIR)/app/ui -lui $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)
	$(MAKE) -C $(CONFIG_DIR) clean
	$(MAKE) -C $(BSP_DIR)/lcd clean
	$(MAKE) -C $(BSP_DIR)/touch clean
	$(MAKE) -C $(SERVICES_DIR) clean
	$(MAKE) -C $(APP_DIR)/ui clean