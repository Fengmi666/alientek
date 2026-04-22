/**
 * @file ui_types.h
 * @brief UI系统核心类型定义
 *
 * 定义UI系统使用的基本数据类型、结构体、Widget基类和枚举
 */

#ifndef __UI_TYPES_H__
#define __UI_TYPES_H__

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    SCREEN_HOME = 0,
    SCREEN_NAVIGATION,
    SCREEN_MUSIC,
    SCREEN_SETTINGS,
    SCREEN_REARVIEW,
    SCREEN_COUNT
} UIScreen;

typedef enum {
    WIDGET_TYPE_BASE = 0,
    WIDGET_TYPE_BUTTON,
    WIDGET_TYPE_LABEL,
    WIDGET_TYPE_STATUSBAR,
} WidgetType;

typedef enum {
    WIDGET_STATE_NORMAL = 0,
    WIDGET_STATE_PRESSED,
    WIDGET_STATE_DISABLED,
} WidgetState;

typedef struct Widget Widget;
typedef struct UIContext UIContext;
typedef struct UIScreenOps UIScreenOps;

struct Widget {
    WidgetType type;
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
    WidgetState state;
    bool visible;
    bool needs_redraw;
    void (*draw)(struct Widget* w, UIContext* ctx);
    void (*on_touch)(struct Widget* w, UIContext* ctx, int x, int y, bool pressed);
    bool (*contains)(struct Widget* w, int x, int y);
    void* user_data;
};

struct UIContext {
    uint32_t screen_width;
    uint32_t screen_height;
    UIScreen current_screen;
    bool needs_redraw;
    int animation_frame;
    int screen_stack[4];
    int stack_top;
    Widget* focused_widget;
};

struct UIScreenOps {
    UIScreen id;
    void (*on_enter)(UIContext* ctx);
    void (*on_exit)(UIContext* ctx);
    void (*draw)(UIContext* ctx);
    void (*handle_touch)(UIContext* ctx, int x, int y, bool pressed);
};

void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t wdt, uint32_t h);
bool widget_contains(Widget* w, int x, int y);
void widget_set_state(Widget* w, WidgetState state);
void widget_set_visible(Widget* w, bool visible);
void widget_set_user_data(Widget* w, void* data);
void* widget_get_user_data(Widget* w);
void widget_draw(Widget* w, UIContext* ctx);
void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);
void widget_mark_needs_redraw(Widget* w);
void widget_clear_needs_redraw(Widget* w);
bool widget_needs_redraw(Widget* w);

typedef struct {
    float temperature;
    float humidity;
    int sensor1;
    int sensor2;
    int sensor3;
    int sensor4;
    int gps_signal;
    int battery_level;
    int data_valid;
} SensorData;

typedef struct {
    float (*get_temperature)(void);
    float (*get_humidity)(void);
    int (*get_sensor1)(void);
    int (*get_sensor2)(void);
    int (*get_sensor3)(void);
    int (*get_sensor4)(void);
} SensorInterface;

#endif