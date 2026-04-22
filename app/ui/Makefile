.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/app/ui
CC = arm-linux-gnueabihf-gcc
AR = arm-linux-gnueabihf-ar
RANLIB = arm-linux-gnueabihf-ranlib
CFLAGS = -Wall -O2 -fPIC -I$(PROJECT_ROOT) -I$(PROJECT_ROOT)/app -I$(PROJECT_ROOT)/bsp/lcd -I$(PROJECT_ROOT)/bsp/touch -I$(PROJECT_ROOT)/app/ui
ifneq ($(FREETYPE_INC_DIR),)
CFLAGS += -I$(FREETYPE_INC_DIR)
endif

SRCS = ui_widgets.c ui_manager.c screens/screen_home.c screens/screen_settings.c \
       screens/screen_nav.c screens/screen_music.c screens/screen_rearview.c
OBJS = $(SRCS:.c=.o)
LIBNAME = libui.a

all: $(BUILD_DIR)/$(LIBNAME)

$(BUILD_DIR)/$(LIBNAME): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(AR) rcs $@ $^
	$(RANLIB) $@
	rm -f $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	rm -rf $(BUILD_DIR)