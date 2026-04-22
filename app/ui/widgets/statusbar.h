/**
 * @file statusbar.h
 * @brief 状态栏组件
 *
 * 复合组件：包含时间显示、温度湿度显示
 *
 * StatusBar是一个复合UI组件
 * 内部组合了多个Label组件，分别用于显示标题、时间和电量
 * 同时管理温湿度数据的显示
 *
 * 组件构成：
 * - 标题标签（"CAR"）
 * - 时间标签（实时更新）
 * - 电量标签（显示百分比）
 *
 * 特点：
 * - 时间每分钟自动更新一次
 * - 支持设置温湿度和电量数据
 * - 自动管理内部子组件的创建和绘制
 */

#ifndef __UI_STATUSBAR_H__
#define __UI_STATUSBAR_H__

#include "widget.h"
#include "label.h"

/**
 * @brief 状态栏组件结构体
 *
 * 复合组件，包含背景Widget和三个子Label组件
 * 同时存储温湿度和电量数据
 */
typedef struct StatusBar StatusBar;

/**
 * @brief 状态栏传感器数据结构
 *
 * 存储状态栏需要显示的传感器数据
 */
typedef struct {
    float temperature;     /**< 温度值（摄氏度） */
    float humidity;        /**< 湿度值（百分比） */
    int battery_level;     /**< 电池电量（0-100） */
} StatusBarData;

/**
 * @brief 状态栏结构体定义
 *
 * 包含一个Widget基类和三个Label子组件
 * 以及状态栏相关的数据存储
 */
struct StatusBar {
    Widget base;                  /**< Widget基类 */
    Label title;                 /**< 标题标签，显示"CAR" */
    Label time_label;            /**< 时间标签，格式HH:MM */
    Label battery_label;         /**< 电量标签，显示"XX%" */
    StatusBarData data;          /**< 当前传感器数据 */
    int last_minute;             /**< 上次更新时间（分钟），用于判断是否需要更新时间显示 */
};

/**
 * @brief 创建状态栏组件
 *
 * 初始化状态栏及其内部所有子组件
 * 会创建标题、时间、电量三个Label
 *
 * 创建后状态栏默认显示：
 * - 标题："CAR"
 * - 时间："00:00"（初始化）
 * - 电量：85%
 * - 温湿度：25.0°C, 60.0%
 *
 * @param sb 状态栏指针
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 状态栏宽度
 */
void statusbar_create(StatusBar* sb, uint32_t x, uint32_t y, uint32_t width);

/**
 * @brief 设置状态栏数据
 *
 * 更新状态栏显示的温湿度和电量数据
 * 会标记状态栏需要重绘
 *
 * @param sb 状态栏指针
 * @param temp 温度值
 * @param humidity 湿度值
 * @param battery 电量百分比（0-100）
 */
void statusbar_set_data(StatusBar* sb, float temp, float humidity, int battery);

/**
 * @brief 更新时间显示
 *
 * 检查当前时间是否与上次更新不同
 * 如果分钟数发生变化，则更新时间标签
 *
 * 此函数会在绘制时被自动调用
 * 采用优化策略：仅在分钟变化时更新，避免不必要的重绘
 *
 * @param sb 状态栏指针
 */
void statusbar_update_time(StatusBar* sb);

/**
 * @brief 状态栏绘制函数
 *
 * 实现Widget的draw函数指针
 * 绘制状态栏背景和各子组件
 *
 * 绘制流程：
 * 1. 绘制状态栏背景矩形
 * 2. 绘制标题标签
 * 3. 更新时间（如果需要）
 * 4. 绘制时间标签
 * 5. 更新并绘制电量标签
 *
 * @param w Widget指针（实际上是StatusBar*）
 * @param ctx UI上下文指针
 */
void statusbar_draw(Widget* w, UIContext* ctx);

#endif
