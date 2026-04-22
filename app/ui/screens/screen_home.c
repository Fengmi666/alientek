/**
 * @file screen_home.c
 * @brief 首页（主屏幕）实现
 *
 * 主页是用户进入系统后看到的第一个界面
 * 提供导航到各个功能模块的入口
 *
 * 界面布局：
 * - 顶部状态栏（由ui_widgets_draw_status_bar绘制）
 * - 中部功能按钮区（导航、音乐、后视、设置）
 * - 温湿度显示区
 * - 底部工具栏（由ui_widgets_draw_bottom_bar绘制）
 *
 * 功能按钮：
 * - NAV/导航：进入导航屏幕
 * - MUSIC/音乐：进入音乐屏幕
 * - REAR/后视：进入后视屏幕
 * - CONFIG/设置：进入设置屏幕
 */

#include <stdio.h>
#include "screen_home.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

/* 声明外部全局变量
 * screen_width和screen_height在ui_manager.c中定义
 * 表示LCD屏幕的实际分辨率
 * 用于计算UI元素的布局位置 */
extern uint32_t screen_width;
extern uint32_t screen_height;

/**
 * @brief 进入主页回调
 *
 * 当用户从其他屏幕返回主页时调用
 * 目前仅打印日志
 */
static void screen_home_on_enter(UIContext *ctx);

/**
 * @brief 退出主页回调
 *
 * 当用户从主页进入其他屏幕时调用
 * 目前仅打印日志
 */
static void screen_home_on_exit(UIContext *ctx);

/**
 * @brief 主页绘制实现
 *
 * 绘制主页的所有UI元素：
 * 1. 清除屏幕（背景色）
 * 2. 绘制状态栏
 * 3. 绘制温湿度显示
 * 4. 绘制4个功能按钮
 * 5. 绘制底部工具栏
 */
static void screen_home_draw_impl(UIContext *ctx);

/**
 * @brief 主页触摸处理实现
 *
 * 检测触摸位置，判断用户点击了哪个功能按钮
 * 并执行相应的屏幕切换
 *
 * 按钮区域划分：
 * - NAV按钮：第一个按钮
 * - MUSIC按钮：第二个按钮
 * - REAR按钮：第三个按钮
 * - CONFIG按钮：第四个按钮
 */
static void screen_home_touch_impl(UIContext *ctx, int x, int y, bool pressed);

/**
 * @brief 主页屏幕操作函数表
 *
 * 定义主页的四个生命周期函数
 * 包含进入/退出回调、绘制函数、触摸处理函数
 */
const UIScreenOps screen_home_ops = {
    /* 屏幕ID，标识这是主页
     * 与UIScreen枚举中的SCREEN_HOME对应 */
    .id = SCREEN_HOME,

    /* 进入回调，进入主页时调用
     * 可用于初始化主页数据等 */
    .on_enter = screen_home_on_enter,

    /* 退出回调，离开主页时调用
     * 可用于保存主页状态等 */
    .on_exit = screen_home_on_exit,

    /* 绘制函数，绘制主页UI
     * 主循环会定期调用此函数重绘屏幕 */
    .draw = screen_home_draw_impl,

    /* 触摸处理函数，处理主页上的触摸事件
     * 当用户触摸主页区域时调用 */
    .handle_touch = screen_home_touch_impl,
};

/**
 * @brief 进入主页实现
 *
 * 当屏幕切换到主页时调用
 * 用于执行进入主页时的初始化操作
 *
 * @param ctx UI上下文指针（未使用）
 */
static void screen_home_on_enter(UIContext *ctx)
{
    /* 标记ctx参数未使用
     * ctx参数是UIScreenOps函数表要求的
     * 但进入主页时不需要使用它 */
    (void)ctx;

    /* 打印调试信息
     * 便于追踪屏幕切换流程
     * [Screen]标记表示屏幕相关事件
     * HOME enter表示进入了主页 */
    printf("[Screen] HOME enter\n");
}

/**
 * @brief 退出主页实现
 *
 * 当屏幕从主页切换到其他屏幕时调用
 * 用于执行退出主页时的清理操作
 *
 * @param ctx UI上下文指针（未使用）
 */
static void screen_home_on_exit(UIContext *ctx)
{
    /* 标记ctx参数未使用 */
    (void)ctx;

    /* 打印调试信息
     * 便于追踪屏幕切换流程
     * HOME exit表示正在退出主页 */
    printf("[Screen] HOME exit\n");
}

/**
 * @brief 主页绘制实现
 *
 * 绘制主页的完整界面
 * 每次调用都会重新绘制所有UI元素
 */
static void screen_home_draw_impl(UIContext *ctx)
{
    /* Step 0: 标记ctx参数未使用
     * 因为本函数直接使用screen_width/screen_height全局变量
     * 不需要通过ctx获取屏幕尺寸 */
    (void)ctx;

    /* ========== Step 1: 清除屏幕背景 ========== */

    /* 使用lcd_clear清除整个屏幕
     * 使用UI_COLOR_BG定义的深蓝色作为背景色
     * 这样可以确保屏幕干净，没有残留内容
     * 相当于每次绘制前重置屏幕状态 */
    lcd_clear(UI_COLOR_BG);

    /* ========== Step 2: 绘制顶部状态栏 ========== */

    /* 调用ui_widgets_draw_status_bar绘制状态栏
     * 状态栏包含：
     * - 左侧标题"CAR"（蓝色高亮）
     * - 中间时间显示（白色）
     * - 右侧电量百分比（白色）
     * 位置固定在屏幕顶部 */
    ui_widgets_draw_status_bar();

    /* ========== Step 3: 绘制温湿度显示 ========== */

    /* 调用ui_widgets_draw_temp_humidity绘制温湿度
     * 参数25.5表示温度25.5摄氏度
     * 参数60.0表示湿度60%
     * 显示位置在屏幕中央偏上区域
     * 格式为：
     * TEMP: 25.5 C
     * HUM: 60.0 % */
    ui_widgets_draw_temp_humidity(25.5, 60.0);

    /* ========== Step 4: 计算按钮区域布局 ========== */

    /* 计算功能按钮区域的Y坐标
     * 从配置中获取按钮区域的垂直起始位置
     * UI_HOME_BTN_AREA_Y定义按钮区域距离屏幕顶部的像素数 */
    uint32_t btn_area_y = UI_HOME_BTN_AREA_Y;

    /* 计算4个按钮加3个间距的总宽度
     * 每个按钮宽度 = UI_HOME_BTN_WIDTH
     * 按钮之间间距 = UI_HOME_BTN_SPACING
     * 总宽度 = 按钮1 + 间距1 + 按钮2 + 间距2 + 按钮3 + 间距3 + 按钮4
     *        = UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3 */
    uint32_t total_width = UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3;

    /* 计算按钮区域的起始X坐标（水平居中）
     * 起始X = (屏幕宽度 - 按钮总宽度) / 2
     * 这样4个按钮在屏幕上水平居中显示 */
    uint32_t start_x = (screen_width - total_width) / 2;

    /* ========== Step 5: 绘制第一个按钮 - NAV/导航 ========== */

    /* 绘制NAV按钮背景矩形
     * 矩形范围：(start_x, btn_area_y) 到 (start_x+BTN_WIDTH, btn_area_y+BTN_HEIGHT)
     * 使用UI_COLOR_BUTTON作为背景色 */
    lcd_fill(start_x, btn_area_y, start_x + UI_HOME_BTN_WIDTH, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);

    /* 绘制NAV按钮的主文字"NAV"
     * 位置：按钮内偏左上
     * X偏移：start_x + 20
     * Y偏移：btn_area_y + 25
     * 使用UI_COLOR_TEXT白色文字 */
    lcd_draw_string_cn(start_x + 20, btn_area_y + 25, "NAV", UI_COLOR_TEXT);

    /* 绘制NAV按钮的副文字"导航"
     * 位置：主文字下方
     * X偏移：start_x + 15
     * Y偏移：btn_area_y + 45
     * 使用UI_COLOR_TEXT_DIM暗淡灰色，表示这是副标题 */
    lcd_draw_string_cn(start_x + 15, btn_area_y + 45, "导航", UI_COLOR_TEXT_DIM);

    /* ========== Step 6: 绘制第二个按钮 - MUSIC/音乐 ========== */

    /* 计算MUSIC按钮的X坐标
     * MUSIC按钮位于第一个按钮右侧
     * X = start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING */
    uint32_t music_btn_x = start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING;

    /* 绘制MUSIC按钮背景矩形 */
    lcd_fill(music_btn_x, btn_area_y, music_btn_x + UI_HOME_BTN_WIDTH, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);

    /* 绘制MUSIC按钮的主文字"MUSIC"
     * 位置：按钮内偏左上
     * X偏移：music_btn_x + 20
     * Y偏移：btn_area_y + 25 */
    lcd_draw_string_cn(music_btn_x + 20, btn_area_y + 25, "MUSIC", UI_COLOR_TEXT);

    /* 绘制MUSIC按钮的副文字"音乐"
     * 位置：主文字下方
     * X偏移：music_btn_x + 23
     * Y偏移：btn_area_y + 45 */
    lcd_draw_string_cn(music_btn_x + 23, btn_area_y + 45, "音乐", UI_COLOR_TEXT_DIM);

    /* ========== Step 7: 绘制第三个按钮 - REAR/后视 ========== */

    /* 计算REAR按钮的X坐标
     * REAR按钮位于第二个按钮右侧
     * X = start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2 */
    uint32_t rear_btn_x = start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2;

    /* 绘制REAR按钮背景矩形 */
    lcd_fill(rear_btn_x, btn_area_y, rear_btn_x + UI_HOME_BTN_WIDTH, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);

    /* 绘制REAR按钮的主文字"REAR"
     * 位置：按钮内偏左上
     * X偏移：rear_btn_x + 15
     * Y偏移：btn_area_y + 25 */
    lcd_draw_string_cn(rear_btn_x + 15, btn_area_y + 25, "REAR", UI_COLOR_TEXT);

    /* 绘制REAR按钮的副文字"后视"
     * 位置：主文字下方
     * X偏移：rear_btn_x + 23
     * Y偏移：btn_area_y + 45 */
    lcd_draw_string_cn(rear_btn_x + 23, btn_area_y + 45, "后视", UI_COLOR_TEXT_DIM);

    /* ========== Step 8: 绘制第四个按钮 - CONFIG/设置 ========== */

    /* 计算CONFIG按钮的X坐标
     * CONFIG按钮位于第三个按钮右侧
     * X = start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3 */
    uint32_t config_btn_x = start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3;

    /* 绘制CONFIG按钮背景矩形 */
    lcd_fill(config_btn_x, btn_area_y, config_btn_x + UI_HOME_BTN_WIDTH, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);

    /* 绘制CONFIG按钮的主文字"CONFIG"
     * 位置：按钮内偏左上
     * X偏移：config_btn_x + 20
     * Y偏移：btn_area_y + 25 */
    lcd_draw_string_cn(config_btn_x + 20, btn_area_y + 25, "CONFIG", UI_COLOR_TEXT);

    /* 绘制CONFIG按钮的副文字"设置"
     * 位置：主文字下方
     * X偏移：config_btn_x + 23
     * Y偏移：btn_area_y + 45 */
    lcd_draw_string_cn(config_btn_x + 23, btn_area_y + 45, "设置", UI_COLOR_TEXT_DIM);

    /* ========== Step 9: 绘制底部工具栏 ========== */

    /* 调用ui_widgets_draw_bottom_bar绘制底部工具栏
     * 工具栏包含三个功能按钮：CONFIG、REFRESH、ABOUT
     * 位于屏幕底部固定位置
     * 这是所有屏幕共用的底部栏 */
    ui_widgets_draw_bottom_bar();
}

/**
 * @brief 主页触摸处理实现
 *
 * 处理主页上的触摸事件
 * 判断用户点击了哪个功能按钮，并执行相应的屏幕切换
 *
 * @param ctx UI上下文指针（未使用）
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed 触摸状态（未使用，本函数不区分按下/释放）
 */
static void screen_home_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    /* Step 0: 标记参数未使用
     * ctx和pressed参数在函数中不使用
     * ctx未使用因为直接访问screen_width/screen_height全局变量
     * pressed未使用因为触摸处理不区分按下和释放状态
     * 但函数签名需要这些参数以匹配UIScreenOps的要求 */
    (void)pressed;
    (void)ctx;

    /* ========== Step 1: 计算按钮区域布局（与绘制函数相同的计算） ========== */

    /* 获取功能按钮区域的Y坐标起始位置
     * 与screen_home_draw_impl中的计算相同
     * 确保触摸检测的区域与绘制区域一致 */
    uint32_t btn_area_y = UI_HOME_BTN_AREA_Y;

    /* 计算4个按钮加3个间距的总宽度和起始X坐标
     * 用于确定每个按钮的水平范围 */
    uint32_t total_width = UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3;
    uint32_t start_x = (screen_width - total_width) / 2;

    /* ========== Step 2: 判断触摸位置是否在按钮区域内 ========== */

    /* 首先检查Y坐标是否在按钮区域的垂直范围内
     * btn_area_y <= y <= btn_area_y + UI_HOME_BTN_HEIGHT
     * 如果Y坐标不在这个范围内，说明用户没有点击任何功能按钮
     * 直接返回，不做任何处理 */
    if (y >= btn_area_y && y <= btn_area_y + UI_HOME_BTN_HEIGHT) {
        /* Y坐标在按钮区域内，继续检查X坐标 */

        /* ========== Step 2a: 检查是否点击了NAV按钮（第一个按钮） ========== */

        /* NAV按钮的X范围：[start_x, start_x + UI_HOME_BTN_WIDTH)
         * 如果X坐标在这个范围内，说明用户点击了NAV按钮 */
        if (x >= start_x && x <= start_x + UI_HOME_BTN_WIDTH) {
            /* 调用ui_manager_navigate_to切换到导航屏幕
             * 导航屏幕ID为SCREEN_NAVIGATION
             * UI管理器会处理屏幕切换的完整流程：
             * 1. 调用主页的on_exit回调
             * 2. 将主页压入栈
             * 3. 切换到导航屏幕
             * 4. 调用导航屏幕的on_enter回调 */
            ui_manager_navigate_to(SCREEN_NAVIGATION);
        }

        /* ========== Step 2b: 检查是否点击了MUSIC按钮（第二个按钮） ========== */

        /* MUSIC按钮的X范围：[start_x + BTN_WIDTH + SPACING, start_x + BTN_WIDTH*2 + SPACING)
         * 使用else if确保只会匹配一个按钮
         * 只有当前面的条件都不满足时才会检查这个 */
        else if (x >= start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 2 + UI_HOME_BTN_SPACING) {
            /* 切换到音乐屏幕 */
            ui_manager_navigate_to(SCREEN_MUSIC);
        }

        /* ========== Step 2c: 检查是否点击了REAR按钮（第三个按钮） ========== */

        /* REAR按钮的X范围：[start_x + (BTN_WIDTH+SPACING)*2, start_x + BTN_WIDTH*3 + SPACING*2) */
        else if (x >= start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2 &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 3 + UI_HOME_BTN_SPACING * 2) {
            /* 切换到后视屏幕 */
            ui_manager_navigate_to(SCREEN_REARVIEW);
        }

        /* ========== Step 2d: 检查是否点击了CONFIG按钮（第四个按钮） ========== */

        /* CONFIG按钮的X范围：[start_x + (BTN_WIDTH+SPACING)*3, start_x + BTN_WIDTH*4 + SPACING*3) */
        else if (x >= start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3 &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3) {
            /* 切换到设置屏幕 */
            ui_manager_navigate_to(SCREEN_SETTINGS);
        }
        /* 如果X坐标不在任何一个按钮范围内，什么都不做 */
    }
    /* 如果Y坐标不在按钮区域内（不在功能区），什么都不做 */
}

/**
 * @brief 主页绘制接口
 *
 * 封装screen_home_draw_impl的接口函数
 * 符合UIScreenOps中draw函数指针的类型要求
 *
 * @param ctx UI上下文指针
 */
void screen_home_draw(UIContext *ctx)
{
    /* 直接调用实现函数
     * 这个封装层提供了更清晰的公共接口
     * 外部模块（如UI管理器）可以通过此函数调用实际的绘制逻辑 */
    screen_home_draw_impl(ctx);
}

/**
 * @brief 主页触摸处理接口
 *
 * 封装screen_home_touch_impl的接口函数
 * 注意：此函数传入pressed=true，但内部忽略此参数
 * 这是因为handle_touch回调需要匹配UIScreenOps的类型签名
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 */
void screen_home_handle_touch(UIContext *ctx, int x, int y)
{
    /* 直接调用实现函数
     * 传入false作为pressed参数
     * 因为主页触摸处理不区分按下和释放
     * 只关心释放时的位置（由UI管理器保证） */
    screen_home_touch_impl(ctx, x, y, false);
}

/**
 * @brief 获取主页操作函数表
 *
 * 提供给UI管理器注册主页的接口
 * UI管理器通过调用此函数获取主页的UIScreenOps
 *
 * @return 主页的UIScreenOps结构体指针
 */
const UIScreenOps* screen_home_get_ops(void)
{
    /* 返回主页操作函数表的地址
     * 返回类型是const UIScreenOps*
     * UI管理器会将此函数表注册到系统中
     * 之后通过screen_home_ops.xxx调用主页的各项功能 */
    return &screen_home_ops;
}
