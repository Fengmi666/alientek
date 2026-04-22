/**
 * @file screen_settings.c
 * @brief 设置界面实现
 *
 * 系统设置界面
 * 显示当前系统的配置信息
 *
 * 界面布局：
 * - 顶部状态栏
 * - 返回按钮
 * - 设置项列表（分辨率、触摸屏、亮度、音量）
 * - 底部工具栏
 */

#include <stdio.h>
#include "screen_settings.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

/* 声明外部全局变量
 * screen_width在ui_manager.c中定义
 * 表示LCD屏幕的实际分辨率宽度 */
extern uint32_t screen_width;

/**
 * @brief 进入设置屏幕回调
 */
static void screen_settings_on_enter(UIContext *ctx);

/**
 * @brief 退出设置屏幕回调
 */
static void screen_settings_on_exit(UIContext *ctx);

/**
 * @brief 设置屏幕绘制实现
 */
static void screen_settings_draw_impl(UIContext *ctx);

/**
 * @brief 设置屏幕触摸处理实现
 */
static void screen_settings_touch_impl(UIContext *ctx, int x, int y, bool pressed);

/**
 * @brief 设置屏幕操作函数表
 */
const UIScreenOps screen_settings_ops = {
    .id = SCREEN_SETTINGS,                 /**< 屏幕ID：设置 */
    .on_enter = screen_settings_on_enter,    /**< 进入回调 */
    .on_exit = screen_settings_on_exit,      /**< 退出回调 */
    .draw = screen_settings_draw_impl,      /**< 绘制函数 */
    .handle_touch = screen_settings_touch_impl, /**< 触摸处理 */
};

/**
 * @brief 进入设置屏幕实现
 */
static void screen_settings_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] SETTINGS enter\n");
}

/**
 * @brief 退出设置屏幕实现
 */
static void screen_settings_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] SETTINGS exit\n");
}

/**
 * @brief 设置屏幕绘制实现
 */
static void screen_settings_draw_impl(UIContext *ctx)
{
    /* Step 0: 标记参数未使用
     * 使用screen_width全局变量获取屏幕宽度
     * 不需要通过ctx获取 */
    (void)ctx;

    /* ========== Step 1: 清除屏幕背景 ========== */

    /* 使用lcd_clear清除整个屏幕
     * 使用UI_COLOR_BG深蓝色作为背景色 */
    lcd_clear(UI_COLOR_BG);

    /* ========== Step 2: 绘制顶部状态栏 ========== */

    /* 调用ui_widgets_draw_status_bar绘制状态栏
     * 包含标题、时间、电量信息 */
    ui_widgets_draw_status_bar();

    /* ========== Step 3: 绘制返回按钮 ========== */

    /* 调用ui_widgets_draw_back_button绘制返回按钮
     * 用户点击可以返回主页 */
    ui_widgets_draw_back_button();

    /* ========== Step 4: 计算设置项起始位置 ========== */

    /* 设置项列表的起始Y坐标
     * 从屏幕顶部往下偏移80像素
     * 避开状态栏和返回按钮区域 */
    uint32_t start_y = 80;

    /* 计算屏幕中央X坐标
     * 用于设置项文字的居中对齐
     * center_x = 屏幕宽度 / 2 */
    uint32_t center_x = screen_width / 2;

    /* ========== Step 5: 绘制"SETTINGS"标题 ========== */

    /* 绘制"SETTINGS"设置标题
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：start_y
     * 使用UI_COLOR_PRIMARY蓝色高亮显示 */
    lcd_draw_string_cn(center_x - 50, start_y, "SETTINGS", UI_COLOR_PRIMARY);

    /* ========== Step 6: 绘制显示设置项 ========== */

    /* 绘制"Display: 480x272"显示分辨率信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：start_y + 50（标题下方50像素）
     * 使用UI_COLOR_TEXT白色正常文字颜色
     * 显示当前LCD屏幕的分辨率 */
    lcd_draw_string_cn(center_x - 60, start_y + 50, "Display: 480x272", UI_COLOR_TEXT);

    /* ========== Step 7: 绘制触摸屏设置项 ========== */

    /* 绘制"Touch: GT911"触摸屏型号信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：start_y + 80（上一个设置项下方30像素）
     * 使用UI_COLOR_TEXT白色文字
     * GT911是汇顶科技生产的电容式触摸屏驱动芯片型号 */
    lcd_draw_string_cn(center_x - 60, start_y + 80, "Touch: GT911", UI_COLOR_TEXT);

    /* ========== Step 8: 绘制亮度设置项 ========== */

    /* 绘制"Brightness: 80%"亮度设置信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：start_y + 110
     * 使用UI_COLOR_TEXT白色文字
     * 显示当前亮度设置为80% */
    lcd_draw_string_cn(center_x - 60, start_y + 110, "Brightness: 80%", UI_COLOR_TEXT);

    /* ========== Step 9: 绘制音量设置项 ========== */

    /* 绘制"Volume: 50%"音量设置信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：start_y + 140（上一个设置项下方30像素）
     * 使用UI_COLOR_TEXT白色文字
     * 显示当前音量设置为50% */
    lcd_draw_string_cn(center_x - 60, start_y + 140, "Volume: 50%", UI_COLOR_TEXT);

    /* ========== Step 10: 绘制底部工具栏 ========== */

    /* 调用ui_widgets_draw_bottom_bar绘制底部工具栏
     * 包含CONFIG、REFRESH、ABOUT三个按钮
     * 位于屏幕底部固定位置 */
    ui_widgets_draw_bottom_bar();
}

/**
 * @brief 设置屏幕触摸处理实现
 *
 * 当前为空实现，不处理任何触摸事件
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed 触摸状态
 */
static void screen_settings_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    /* 标记所有参数未使用
     * 当前设置屏幕不处理触摸事件 */
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

/**
 * @brief 设置屏幕绘制接口
 */
void screen_settings_draw(UIContext *ctx)
{
    screen_settings_draw_impl(ctx);
}

/**
 * @brief 设置屏幕触摸处理接口
 */
void screen_settings_handle_touch(UIContext *ctx, int x, int y)
{
    screen_settings_touch_impl(ctx, x, y, false);
}

/**
 * @brief 获取设置屏幕操作函数表
 */
const UIScreenOps* screen_settings_get_ops(void)
{
    return &screen_settings_ops;
}
