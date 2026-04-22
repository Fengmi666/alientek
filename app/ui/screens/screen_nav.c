/**
 * @file screen_nav.c
 * @brief 导航界面实现
 *
 * GPS导航功能界面
 * 目前显示导航界面的占位符内容
 *
 * 界面布局：
 * - 顶部状态栏
 * - 返回按钮
 * - 导航信息和GPS状态显示
 * - 底部工具栏
 */

#include <stdio.h>
#include "screen_nav.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

/* 声明外部全局变量 */
extern uint32_t screen_width;
extern uint32_t screen_height;

/**
 * @brief 进入导航屏幕回调
 */
static void screen_nav_on_enter(UIContext *ctx);

/**
 * @brief 退出导航屏幕回调
 */
static void screen_nav_on_exit(UIContext *ctx);

/**
 * @brief 导航屏幕绘制实现
 */
static void screen_nav_draw_impl(UIContext *ctx);

/**
 * @brief 导航屏幕触摸处理实现
 */
static void screen_nav_touch_impl(UIContext *ctx, int x, int y, bool pressed);

/**
 * @brief 导航屏幕操作函数表
 */
const UIScreenOps screen_nav_ops = {
    .id = SCREEN_NAVIGATION,           /**< 屏幕ID：导航 */
    .on_enter = screen_nav_on_enter,    /**< 进入回调 */
    .on_exit = screen_nav_on_exit,      /**< 退出回调 */
    .draw = screen_nav_draw_impl,        /**< 绘制函数 */
    .handle_touch = screen_nav_touch_impl, /**< 触摸处理 */
};

/**
 * @brief 进入导航屏幕实现
 */
static void screen_nav_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] NAV enter\n");
}

/**
 * @brief 退出导航屏幕实现
 */
static void screen_nav_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] NAV exit\n");
}

/**
 * @brief 导航屏幕绘制实现
 */
static void screen_nav_draw_impl(UIContext *ctx)
{
    /* Step 0: 标记参数未使用 */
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
     * 用户点击可以返回主页或其他屏幕 */
    ui_widgets_draw_back_button();

    /* ========== Step 4: 计算中央位置 ========== */

    /* 计算屏幕中央坐标
     * 用于居中显示导航信息
     * center_x = 屏幕宽度 / 2
     * center_y = 屏幕高度 / 2 */
    uint32_t center_x = screen_width / 2;
    uint32_t center_y = screen_height / 2;

    /* ========== Step 5: 绘制导航界面标题 ========== */

    /* 绘制"Navigation Screen"导航界面标题
     * X坐标：屏幕中央减去文字宽度的一半（居中）
     * Y坐标：center_y
     * 使用UI_COLOR_PRIMARY蓝色高亮显示 */
    lcd_draw_string_cn(center_x - 60, center_y, "Navigation Screen", UI_COLOR_PRIMARY);

    /* ========== Step 6: 绘制GPS状态信息 ========== */

    /* 绘制"GPS: Searching..."GPS状态信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：center_y + 30（在标题下方）
     * 使用UI_COLOR_TEXT_DIM暗淡灰色
     * 表示GPS正在搜索信号 */
    lcd_draw_string_cn(center_x - 40, center_y + 30, "GPS: Searching...", UI_COLOR_TEXT_DIM);

    /* ========== Step 7: 绘制底部工具栏 ========== */

    /* 调用ui_widgets_draw_bottom_bar绘制底部工具栏
     * 包含CONFIG、REFRESH、ABOUT三个按钮
     * 位于屏幕底部固定位置 */
    ui_widgets_draw_bottom_bar();
}

/**
 * @brief 导航屏幕触摸处理实现
 *
 * 当前为空实现，不处理任何触摸事件
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed 触摸状态
 */
static void screen_nav_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    /* 标记所有参数未使用
     * 当前导航屏幕不处理触摸事件 */
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

/**
 * @brief 导航屏幕绘制接口
 */
void screen_nav_draw(UIContext *ctx)
{
    screen_nav_draw_impl(ctx);
}

/**
 * @brief 导航屏幕触摸处理接口
 */
void screen_nav_handle_touch(UIContext *ctx, int x, int y)
{
    screen_nav_touch_impl(ctx, x, y, false);
}

/**
 * @brief 获取导航屏幕操作函数表
 */
const UIScreenOps* screen_nav_get_ops(void)
{
    return &screen_nav_ops;
}
