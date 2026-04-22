/**
 * @file screen_rearview.c
 * @brief 后视摄像头界面实现
 *
 * 后视摄像头显示界面
 * 用于显示倒车影像
 *
 * 界面布局：
 * - 顶部状态栏
 * - 返回按钮
 * - 视频输入状态显示
 * - 底部工具栏
 */

#include <stdio.h>
#include "screen_rearview.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

/* 声明外部全局变量 */
extern uint32_t screen_width;
extern uint32_t screen_height;

/**
 * @brief 进入后视屏幕回调
 */
static void screen_rearview_on_enter(UIContext *ctx);

/**
 * @brief 退出后视屏幕回调
 */
static void screen_rearview_on_exit(UIContext *ctx);

/**
 * @brief 后视屏幕绘制实现
 */
static void screen_rearview_draw_impl(UIContext *ctx);

/**
 * @brief 后视屏幕触摸处理实现
 */
static void screen_rearview_touch_impl(UIContext *ctx, int x, int y, bool pressed);

/**
 * @brief 后视屏幕操作函数表
 */
const UIScreenOps screen_rearview_ops = {
    .id = SCREEN_REARVIEW,               /**< 屏幕ID：后视 */
    .on_enter = screen_rearview_on_enter,  /**< 进入回调 */
    .on_exit = screen_rearview_on_exit,    /**< 退出回调 */
    .draw = screen_rearview_draw_impl,    /**< 绘制函数 */
    .handle_touch = screen_rearview_touch_impl, /**< 触摸处理 */
};

/**
 * @brief 进入后视屏幕实现
 */
static void screen_rearview_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] REARVIEW enter\n");
}

/**
 * @brief 退出后视屏幕实现
 */
static void screen_rearview_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] REARVIEW exit\n");
}

/**
 * @brief 后视屏幕绘制实现
 */
static void screen_rearview_draw_impl(UIContext *ctx)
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
     * 用户点击可以返回主页 */
    ui_widgets_draw_back_button();

    /* ========== Step 4: 计算中央位置 ========== */

    /* 计算屏幕中央坐标
     * 用于居中显示后视摄像头信息
     * center_x = 屏幕宽度 / 2
     * center_y = 屏幕高度 / 2 */
    uint32_t center_x = screen_width / 2;
    uint32_t center_y = screen_height / 2;

    /* ========== Step 5: 绘制后视摄像头标题 ========== */

    /* 绘制"Rear Camera"后视摄像头标题
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：center_y - 20
     * 使用UI_COLOR_PRIMARY蓝色高亮显示 */
    lcd_draw_string_cn(center_x - 50, center_y - 20, "Rear Camera", UI_COLOR_PRIMARY);

    /* ========== Step 6: 绘制视频输入状态 ========== */

    /* 绘制"Video Input Active"视频输入状态信息
     * X坐标：屏幕中央减去文字宽度的一半
     * Y坐标：center_y + 10（在标题下方）
     * 使用UI_COLOR_TEXT_DIM暗淡灰色
     * 表示视频输入处于激活状态 */
    lcd_draw_string_cn(center_x - 60, center_y + 10, "Video Input Active", UI_COLOR_TEXT_DIM);

    /* ========== Step 7: 绘制底部工具栏 ========== */

    /* 调用ui_widgets_draw_bottom_bar绘制底部工具栏
     * 包含CONFIG、REFRESH、ABOUT三个按钮
     * 位于屏幕底部固定位置 */
    ui_widgets_draw_bottom_bar();
}

/**
 * @brief 后视屏幕触摸处理实现
 *
 * 当前为空实现，不处理任何触摸事件
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed 触摸状态
 */
static void screen_rearview_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    /* 标记所有参数未使用
     * 当前后视屏幕不处理触摸事件 */
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

/**
 * @brief 后视屏幕绘制接口
 */
void screen_rearview_draw(UIContext *ctx)
{
    screen_rearview_draw_impl(ctx);
}

/**
 * @brief 后视屏幕触摸处理接口
 */
void screen_rearview_handle_touch(UIContext *ctx, int x, int y)
{
    screen_rearview_touch_impl(ctx, x, y, false);
}

/**
 * @brief 获取后视屏幕操作函数表
 */
const UIScreenOps* screen_rearview_get_ops(void)
{
    return &screen_rearview_ops;
}
