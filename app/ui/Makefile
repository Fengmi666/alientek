.PHONY: all clean

BUILD_DIR = $(PROJECT_ROOT)/build/app/ui
CC = arm-linux-gnueabihf-gcc
AR = arm-linux-gnueabihf-ar
RANLIB = arm-linux-gnueabihf-ranlib
CFLAGS = -Wall -O2 -fPIC \
    -I$(PROJECT_ROOT) \
    -I$(PROJECT_ROOT)/app \
    -I$(PROJECT_ROOT)/bsp/lcd \
    -I$(PROJECT_ROOT)/bsp/touch \
    -I$(PROJECT_ROOT)/app/ui \
    -I$(PROJECT_ROOT)/app/ui/core \
    -I$(PROJECT_ROOT)/app/ui/widgets \
    -I$(PROJECT_ROOT)/app/ui/utils
ifneq ($(FREETYPE_INC_DIR),)
CFLAGS += -I$(FREETYPE_INC_DIR)
endif

CORE_SRCS = core/ui_manager.c
WIDGET_SRCS = widgets/widget.c widgets/button.c widgets/label.c widgets/statusbar.c widgets/ui_widgets.c
UTILS_SRCS = utils/ui_layout.c utils/ui_anim.c
SCREEN_SRCS = screens/screen_home.c screens/screen_settings.c \
              screens/screen_nav.c screens/screen_music.c screens/screen_rearview.c

SRCS = $(CORE_SRCS) $(WIDGET_SRCS) $(UTILS_SRCS) $(SCREEN_SRCS)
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