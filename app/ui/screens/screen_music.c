/**
 * @file screen_music.c
 * @brief 音乐播放界面实现
 *
 * 音乐播放控制界面
 * 目前显示播放器的基本UI和控制按钮
 *
 * 界面布局：
 * - 顶部状态栏
 * - 返回按钮
 * - 播放信息显示区
 * - 播放控制按钮（PREV, PLAY/PAUSE, NEXT）
 * - 底部工具栏
 */

#include <stdio.h>
#include "screen_music.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

/* 声明外部全局变量
 * screen_width和screen_height在ui_manager.c中定义
 * 表示LCD屏幕的实际分辨率 */
extern uint32_t screen_width;
extern uint32_t screen_height;

/**
 * @brief 进入音乐屏幕回调
 *
 * 当用户从其他屏幕切换到音乐屏幕时调用
 */
static void screen_music_on_enter(UIContext *ctx);

/**
 * @brief 退出音乐屏幕回调
 *
 * 当用户从音乐屏幕切换到其他屏幕时调用
 */
static void screen_music_on_exit(UIContext *ctx);

/**
 * @brief 音乐屏幕绘制实现
 *
 * 绘制音乐播放界面的所有UI元素
 */
static void screen_music_draw_impl(UIContext *ctx);

/**
 * @brief 音乐屏幕触摸处理实现
 *
 * 处理音乐屏幕上的触摸事件
 */
static void screen_music_touch_impl(UIContext *ctx, int x, int y, bool pressed);

/**
 * @brief 音乐屏幕操作函数表
 *
 * 定义音乐屏幕的四个生命周期函数
 */
const UIScreenOps screen_music_ops = {
    .id = SCREEN_MUSIC,              /**< 屏幕ID：音乐屏幕 */
    .on_enter = screen_music_on_enter, /**< 进入回调 */
    .on_exit = screen_music_on_exit,   /**< 退出回调 */
    .draw = screen_music_draw_impl,   /**< 绘制函数 */
    .handle_touch = screen_music_touch_impl, /**< 触摸处理 */
};

/**
 * @brief 进入音乐屏幕实现
 *
 * @param ctx UI上下文指针
 */
static void screen_music_on_enter(UIContext *ctx)
{
    /* 标记ctx参数未使用
     * 进入音乐屏幕时不需要使用UI上下文 */
    (void)ctx;

    /* 打印调试信息，追踪屏幕切换 */
    printf("[Screen] MUSIC enter\n");
}

/**
 * @brief 退出音乐屏幕实现
 *
 * @param ctx UI上下文指针
 */
static void screen_music_on_exit(UIContext *ctx)
{
    /* 标记ctx参数未使用 */
    (void)ctx;

    /* 打印调试信息 */
    printf("[Screen] MUSIC exit\n");
}

/**
 * @brief 音乐屏幕绘制实现
 *
 * 绘制音乐播放界面的完整内容
 */
static void screen_music_draw_impl(UIContext *ctx)
{
    /* Step 0: 标记参数未使用
     * 直接使用全局变量获取屏幕尺寸 */
    (void)ctx;

    /* ========== Step 1: 清除屏幕背景 ========== */

    /* 使用lcd_clear清除整个屏幕
     * 使用UI_COLOR_BG定义的深蓝色作为背景色 */
    lcd_clear(UI_COLOR_BG);

    /* ========== Step 2: 绘制顶部状态栏 ========== */

    /* 调用ui_widgets_draw_status_bar绘制状态栏
     * 包含标题"CAR"、时间、电量信息
     * 位置固定在屏幕顶部 */
    ui_widgets_draw_status_bar();

    /* ========== Step 3: 绘制返回按钮 ========== */

    /* 调用ui_widgets_draw_back_button绘制返回按钮
     * 位于屏幕左上角
     * 用户点击可以返回上一屏幕 */
    ui_widgets_draw_back_button();

    /* ========== Step 4: 计算控制按钮布局 ========== */

    /* 计算屏幕中央坐标
     * 用于定位播放信息显示区和控制按钮
     * center_x = 屏幕宽度 / 2
     * center_y = 屏幕高度 / 2 */
    uint32_t center_x = screen_width / 2;
    uint32_t center_y = screen_height / 2;

    /* 计算控制按钮的Y坐标
     * 位于屏幕中央偏下位置
     * btn_y = center_y + 40 */
    uint32_t btn_y = center_y + 40;

    /* ========== Step 5: 绘制播放信息 ========== */

    /* 绘制"Music Player"标题
     * 位于屏幕上半部分
     * X坐标：屏幕中央减去文字宽度的一半（居中）
     * Y坐标：center_y - 30
     * 使用UI_COLOR_PRIMARY蓝色高亮显示 */
    lcd_draw_string_cn(center_x - 40, center_y - 30, "Music Player", UI_COLOR_PRIMARY);

    /* 绘制"No Track Playing"提示文字
     * 位于标题下方
     * Y坐标：center_y
     * 使用UI_COLOR_TEXT_DIM暗淡灰色
     * 表示当前没有播放任何曲目 */
    lcd_draw_string_cn(center_x - 50, center_y, "No Track Playing", UI_COLOR_TEXT_DIM);

    /* ========== Step 6: 绘制播放控制按钮 ========== */

    /* 绘制PREV（上一首）按钮
     * 位置：播放控制区左侧
     * X范围：[center_x - 100, center_x - 20)
     * 按钮背景使用UI_COLOR_BUTTON
     * 文字使用白色 */
    lcd_fill(center_x - 100, btn_y, center_x - 20, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x - 85, btn_y + 10, "PREV", UI_COLOR_TEXT);

    /* 绘制PLAY/PAUSE（播放/暂停）按钮
     * 位置：播放控制区中间
     * X范围：[center_x - 15, center_x + 15)
     * 按钮背景使用UI_COLOR_BUTTON
     * 文字使用"||"表示暂停图标 */
    lcd_fill(center_x - 15, btn_y, center_x + 15, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x - 5, btn_y + 10, "||", UI_COLOR_TEXT);

    /* 绘制NEXT（下一首）按钮
     * 位置：播放控制区右侧
     * X范围：[center_x + 20, center_x + 100)
     * 按钮背景使用UI_COLOR_BUTTON
     * 文字使用白色 */
    lcd_fill(center_x + 20, btn_y, center_x + 100, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x + 35, btn_y + 10, "NEXT", UI_COLOR_TEXT);

    /* ========== Step 7: 绘制底部工具栏 ========== */

    /* 调用ui_widgets_draw_bottom_bar绘制底部工具栏
     * 包含CONFIG、REFRESH、ABOUT三个按钮
     * 位于屏幕底部固定位置 */
    ui_widgets_draw_bottom_bar();
}

/**
 * @brief 音乐屏幕触摸处理实现
 *
 * 目前为空实现，不处理任何触摸事件
 * 未来可以扩展添加按钮点击响应
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed 触摸状态
 */
static void screen_music_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    /* 标记所有参数未使用
     * 当前音乐屏幕不处理任何触摸事件
     * 所有参数都是函数签名要求的占位符 */
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

/**
 * @brief 音乐屏幕绘制接口
 *
 * @param ctx UI上下文指针
 */
void screen_music_draw(UIContext *ctx)
{
    /* 直接调用实现函数 */
    screen_music_draw_impl(ctx);
}

/**
 * @brief 音乐屏幕触摸处理接口
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 */
void screen_music_handle_touch(UIContext *ctx, int x, int y)
{
    /* 直接调用实现函数，传入false作为pressed参数 */
    screen_music_touch_impl(ctx, x, y, false);
}

/**
 * @brief 获取音乐屏幕操作函数表
 *
 * @return 音乐屏幕的UIScreenOps指针
 */
const UIScreenOps* screen_music_get_ops(void)
{
    /* 返回音乐屏幕操作函数表的地址
     * UI管理器通过此函数注册音乐屏幕 */
    return &screen_music_ops;
}
