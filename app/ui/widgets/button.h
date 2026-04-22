/**
 * @file button.h
 * @brief 按钮组件
 *
 * 带触摸判定与回调的按钮组件
 *
 * Button组件是UI系统中最常用的交互组件
 * 支持以下功能：
 * - 自定义显示文本
 * - 可配置的正常/按下状态颜色
 * - 点击回调机制
 * - 基于Widget基类的组合模式
 *
 * 使用方法：
 * @code
 * Button btn;
 * button_create(&btn, 100, 100, 80, 35, "OK");
 * button_set_callback(&btn, my_callback);
 * // 在绘制循环中
 * button_draw(&btn.base, ctx);
 * // 在触摸处理中
 * button_on_touch(&btn.base, ctx, x, y, pressed);
 * @endcode
 *
 * 颜色配置说明：
 * - bg_color: 按钮正常状态背景色
 * - pressed_bg_color: 按钮按下状态背景色
 * - text_color: 按钮文字颜色（正常和按下状态共用）
 */

#ifndef __UI_BUTTON_H__
#define __UI_BUTTON_H__

#include "widget.h"

/**
 * @brief 按钮回调函数类型定义
 *
 * 当按钮被点击（按下并释放）时调用此回调
 * @param btn 被点击的按钮指针
 * @param ctx UI上下文指针
 */
typedef struct Button Button;
typedef void (*ButtonCallback)(Button* btn, UIContext* ctx);

/**
 * @brief 按钮组件结构体
 *
 * 继承自Widget基类，添加按钮特有的属性
 * 采用组合模式，Widget作为base成员
 */
struct Button {
    Widget base;                  /**< Widget基类，必须放在结构体首位 */

    char text[32];                /**< 按钮显示文本，最大31字符+结束符 */
    uint32_t text_color;          /**< 文字颜色，格式为0x00RRGGBB */
    uint32_t bg_color;            /**< 正常状态背景颜色 */
    uint32_t pressed_bg_color;    /**< 按下状态背景颜色 */

    ButtonCallback callback;     /**< 点击回调函数指针，为NULL时不触发回调 */
};

/**
 * @brief 创建按钮组件
 *
 * 初始化按钮的所有属性，设置默认颜色和文本
 * 内部自动调用widget_init初始化基类
 *
 * 默认值：
 * - text_color = UI_COLOR_TEXT (白色)
 * - bg_color = UI_COLOR_BUTTON (深灰蓝色)
 * - pressed_bg_color = 0x00556677 (稍亮的灰蓝色)
 * - callback = NULL
 *
 * @param btn 按钮结构体指针
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 按钮宽度
 * @param height 按钮高度
 * @param text 按钮显示文本
 */
void button_create(Button* btn, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text);

/**
 * @brief 设置按钮文本
 *
 * 修改按钮显示的文字内容
 * 会自动标记按钮需要重绘
 *
 * @param btn 按钮指针
 * @param text 新的文本内容
 */
void button_set_text(Button* btn, const char* text);

/**
 * @brief 设置按钮颜色
 *
 * 同时设置正常状态背景色、按下状态背景色和文字颜色
 * 修改后自动标记按钮需要重绘
 *
 * @param btn 按钮指针
 * @param normal_bg 正常状态背景色
 * @param pressed_bg 按下状态背景色
 * @param text_col 文字颜色
 */
void button_set_colors(Button* btn, uint32_t normal_bg, uint32_t pressed_bg, uint32_t text_col);

/**
 * @brief 设置按钮点击回调
 *
 * 设置当按钮被点击时调用的回调函数
 * 回调只在按下并释放（click）时触发
 *
 * @param btn 按钮指针
 * @param callback 回调函数指针
 */
void button_set_callback(Button* btn, ButtonCallback callback);

/**
 * @brief 按钮绘制函数
 *
 * 实现Widget的draw函数指针
 * 根据按钮当前状态选择背景色，并绘制文字
 *
 * 绘制逻辑：
 * 1. 根据state选择背景色（normal或pressed）
 * 2. 使用lcd_fill绘制按钮背景
 * 3. 计算文字位置（水平垂直居中）
 * 4. 使用lcd_draw_string_cn绘制文字
 *
 * @param w Widget指针（实际上是Button*）
 * @param ctx UI上下文指针
 */
void button_draw(Widget* w, UIContext* ctx);

/**
 * @brief 按钮触摸处理函数
 *
 * 实现Widget的on_touch函数指针
 * 处理按钮的按下和释放事件
 *
 * 触摸逻辑：
 * 1. 按下（pressed=true）：设置状态为PRESSED，标记重绘
 * 2. 释放（pressed=false）：
 *    - 如果之前是PRESSED状态且设置了callback，调用回调
 *    - 恢复状态为NORMAL
 *
 * @param w Widget指针（实际上是Button*）
 * @param ctx UI上下文指针
 * @param x 触摸X坐标（未使用）
 * @param y 触摸Y坐标（未使用）
 * @param pressed true按下，false释放
 */
void button_on_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);

#endif
