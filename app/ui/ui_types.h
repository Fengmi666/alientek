/**
 * @file ui_types.h
 * @brief UI系统核心类型定义
 *
 * 定义UI系统使用的基本数据类型、结构体和枚举
 */

#ifndef __UI_TYPES_H__
#define __UI_TYPES_H__

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief UI屏幕类型枚举
 *
 * 定义系统支持的所有界面屏幕
 */
typedef enum {
    SCREEN_HOME = 0,
    SCREEN_NAVIGATION,
    SCREEN_MUSIC,
    SCREEN_SETTINGS,
    SCREEN_REARVIEW,
    SCREEN_COUNT
} UIScreen;

/**
 * @brief UI上下文结构体（前向声明）
 */
typedef struct UIContext UIContext;

/**
 * @brief UI上下文结构体
 *
 * 存储UI系统的运行时状态，包括当前屏幕、动画状态和页面导航历史
 */
struct UIContext {
    UIScreen current_screen;
    bool needs_redraw;
    int animation_frame;
    int screen_stack[4];
    int stack_top;
};

/**
 * @brief 屏幕操作结构体（多态抽象）
 *
 * 将每个屏幕的绘制和触摸处理逻辑封装在一起
 */
typedef struct {
    UIScreen id;
    void (*on_enter)(UIContext *ctx);
    void (*on_exit)(UIContext *ctx);
    void (*draw)(UIContext *ctx);
    void (*handle_touch)(UIContext *ctx, int x, int y, bool pressed);
} UIScreenOps;

/**
 * @brief 传感器数据结构体
 */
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

/**
 * @brief 传感器接口结构体
 */
typedef struct {
    float (*get_temperature)(void);
    float (*get_humidity)(void);
    int (*get_sensor1)(void);
    int (*get_sensor2)(void);
    int (*get_sensor3)(void);
    int (*get_sensor4)(void);
} SensorInterface;

#endif