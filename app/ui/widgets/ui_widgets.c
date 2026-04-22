/**
 * @file ui_widgets.c
 * @brief UI通用组件兼容层实现
 *
 * 提供与旧版ui_widgets API的兼容接口
 * 这些函数使用过程式调用方式，但基于UIContext获取屏幕尺寸
 *
 * 背景说明：
 * 这是为了向后兼容而设计的兼容层
 * 旧的代码使用直接函数调用绘制UI元素
 * 新代码应该使用Widget对象系统
 *
 * 设计特点：
 * - 过程式函数接口
 * - 内部通过ui_manager_get_context()获取屏幕信息
 * - 不维护组件状态，每次调用直接绘制
 *
 * 模块依赖关系：
 * - 依赖bsp/lcd/lcd.h提供底层LCD绘制
 * - 依赖ui_manager获取UI上下文
 * - 依赖ui_config获取配置常量
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include "../../bsp/lcd/lcd.h"
#include "../core/ui_manager.h"
#include "../core/ui_config.h"
#include "ui_widgets.h"

/**
 * @brief 静态变量：上次显示的分钟值
 *
 * 用于时间显示优化
 * 仅当分钟数变化时才更新LCD显示
 * 初始化为-1确保首次一定会显示时间
 */
static int g_last_minute = -1;

/**
 * @brief 初始化UI组件库
 *
 * 重置内部状态
 * 主要是重置时间显示的分钟记录
 */
void ui_widgets_init(void)
{
    /* 将上次分钟值重置为-1
     * -1是一个特殊的初始化值
     * 因为实际的分钟值范围是0-59
     * 设置为-1可以确保首次调用ui_widgets_draw_time_display时
     * 一定会触发时间更新（因为 tm_info->tm_min 不可能是-1） */
    g_last_minute = -1;
}

/**
 * @brief 绘制时间显示
 *
 * 获取系统当前时间，只在分钟变化时更新显示
 *
 * 实现逻辑：
 * 1. 获取系统时间
 * 2. 分解出小时和分钟
 * 3. 如果分钟与上次不同：
 *    - 更新g_last_minute
 *    - 格式化时间字符串"HH:MM"
 *    - 计算居中位置
 *    - 绘制时间文字
 *
 * 优化说明：
 * 时间显示不需要每秒更新
 * 只有分钟变化时才需要重绘
 * 这样可以减少不必要的LCD写入操作
 */
void ui_widgets_draw_time_display(void)
{
    /* Step 1: 获取UI上下文指针
     * ui_manager_get_context()返回全局UI上下文
     * 上下文中包含屏幕尺寸等信息
     * 如果返回NULL，表示UI管理器未初始化 */
    UIContext* ctx = ui_manager_get_context();
    if (!ctx) return; /* 空指针检查，防止崩溃 */

    /* Step 2: 声明时间相关变量
     * time_t now: 存储自1970年以来的秒数
     * struct tm* tm_info: 分解后的时间结构体指针
     * char time_str[32]: 存储格式化后的时间字符串 */
    time_t now;
    struct tm *tm_info;
    char time_str[32] = {0}; /* 初始化为0，确保字符串以'\0'结尾 */

    /* Step 3: 获取当前系统时间
     * time()函数返回自1970年1月1日以来的秒数
     * &now是输出参数，函数将结果写入now变量 */
    time(&now);

    /* Step 4: 将时间戳转换为本地时间结构体
     * localtime()将time_t转换为本地时间的struct tm
     * 结构体成员包括：
     * - tm_hour: 小时 (0-23)
     * - tm_min: 分钟 (0-59)
     * - tm_sec: 秒 (0-59)
     * - tm_mday: 日期 (1-31)
     * - tm_mon: 月份 (0-11，需要+1使用)
     * - tm_year: 年份 (需要+1900使用) */
    tm_info = localtime(&now);

    /* Step 5: 检查分钟数是否与上次相同
     * 如果不同，说明时间已经过了一分钟
     * 如果相同，说明还在同一分钟内，不需要更新时间显示
     * 这是优化策略：避免在同一分钟内重复绘制相同的时间 */
    if (g_last_minute != tm_info->tm_min) {
        /* Step 5a: 更新记录的上次分钟值
         * 为下次比较做准备
         * 这样下次调用时，只有分钟变化才会更新 */
        g_last_minute = tm_info->tm_min;

        /* Step 5b: 格式化时间字符串为"HH:MM"格式
         * %02d 表示两位十进制数，不足两位时前导0
         * tm_info->tm_hour: 小时，范围0-23
         * tm_info->tm_min: 分钟，范围0-59
         * 例如：09:05, 14:30 */
        snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);

        /* Step 5c: 计算时间文字的居中X坐标
         * 时间字符串长度约为：2(小时) + 1(冒号) + 2(分钟) = 5个字符
         * 每个字符宽度约为8像素，所以总宽度约5*8=40像素
         * 但为了居中效果更好，使用strlen(time_str)*4
         * 居中公式：X = 屏幕宽度/2 - 文字宽度/2 */
        uint32_t x = ctx->screen_width / 2 - strlen(time_str) * 4;

        /* Step 5d: 绘制时间字符串
         * lcd_draw_string_cn(x, y, text, color)
         * x: 文字起始X坐标（居中）
         * 8: Y坐标（固定在状态栏内）
         * time_str: 要绘制的字符串
         * UI_COLOR_TEXT: 白色文字 */
        lcd_draw_string_cn(x, 8, time_str, UI_COLOR_TEXT);
    }
    /* 如果分钟数与上次相同，不执行任何绘制（节省资源） */
}

/**
 * @brief 绘制状态栏
 *
 * 在屏幕顶部绘制状态栏区域
 * 包含标题、时间、电量等信息
 *
 * 绘制内容：
 * 1. 状态栏背景矩形（深色）
 * 2. 左侧标题"CAR"（蓝色高亮）
 * 3. 中间时间（通过ui_widgets_draw_time_display）
 * 4. 右侧电量"85%"（白色）
 *
 * 位置参数：
 * - 背景：(0, 0) 到 (screen_width, UI_STATUS_BAR_HEIGHT)
 * - 标题：x=5, y=8
 * - 时间：屏幕水平中央
 * - 电量：屏幕右侧，x=screen_width-35
 */
void ui_widgets_draw_status_bar(void)
{
    /* Step 1: 获取UI上下文指针
     * 用于获取屏幕尺寸等全局信息
     * 如果返回NULL，直接返回不做任何操作 */
    UIContext* ctx = ui_manager_get_context();
    if (!ctx) return;

    /* Step 2: 绘制状态栏背景矩形
     * 使用lcd_fill填充矩形区域
     * 矩形参数：(左X, 上Y, 右X, 下Y, 颜色)
     * 起点：(0, UI_STATUS_BAR_Y) 即 (0, 0)
     * 终点：(screen_width-1, UI_STATUS_BAR_HEIGHT) 即 (屏幕右边缘, 25像素处)
     * 注意：右边界用screen_width-1是因为lcd_fill通常是左闭右开区间
     * 颜色使用UI_COLOR_STATUS_BAR定义的深色背景 */
    lcd_fill(0, UI_STATUS_BAR_Y, ctx->screen_width - 1, UI_STATUS_BAR_HEIGHT, UI_COLOR_STATUS_BAR);

    /* Step 3: 绘制左侧标题"CAR"
     * 位置固定在状态栏左边缘
     * x=5: 右偏移5像素，避免贴边
     * y=8: 垂直位置在状态栏内居中偏上
     * 颜色使用UI_COLOR_PRIMARY（蓝色），突出显示 */
    lcd_draw_string_cn(5, 8, "CAR", UI_COLOR_PRIMARY);

    /* Step 4: 绘制中间时间显示
     * 调用ui_widgets_draw_time_display函数
     * 该函数内部会检查分钟是否变化
     * 如果变化则更新时间显示，如果没变则不做任何操作
     * 时间会显示在屏幕水平中央 */
    ui_widgets_draw_time_display();

    /* Step 5: 绘制右侧电量显示
     * 位置固定在状态栏右边缘
     * x = screen_width - 35: 右对齐，偏移35像素
     * y=8: 与标题和时间相同的垂直位置
     * 显示固定的"85%"字符串
     * 颜色使用UI_COLOR_TEXT（白色） */
    lcd_draw_string_cn(ctx->screen_width - 35, 8, "85%", UI_COLOR_TEXT);
}

/**
 * @brief 绘制底部工具栏
 *
 * 在屏幕底部绘制工具栏区域
 * 包含三个功能按钮
 *
 * 按钮布局计算：
 * 1. 计算按钮区域Y坐标 = screen_height - UI_BOTTOM_BAR_Y_OFFSET
 * 2. 计算三个按钮的总宽度 = BTN_WIDTH * 3 + SPACING * 2
 * 3. 计算起始X坐标 = (screen_width - 总宽度) / 2 居中
 *
 * 三个按钮：
 * - CONFIG（左）  ：正常状态文字色
 * - REFRESH（中）：高亮文字色
 * - ABOUT（右）   ：正常状态文字色
 *
 * 背景填充区域比按钮稍大，上下各留5像素边距
 */
void ui_widgets_draw_bottom_bar(void)
{
    /* Step 1: 获取UI上下文指针
     * 用于获取屏幕高度和宽度
     * 以实现动态居中布局 */
    UIContext* ctx = ui_manager_get_context();
    if (!ctx) return;

    /* Step 2: 计算按钮区域的Y坐标
     * 按钮区域位于屏幕底部
     * Y坐标 = 屏幕高度 - 底部偏移量
     * UI_BOTTOM_BAR_Y_OFFSET 定义了距底部的距离
     * 这样可以确保按钮区域始终在屏幕底部固定位置 */
    uint32_t btn_y = ctx->screen_height - UI_BOTTOM_BAR_Y_OFFSET;

    /* Step 3: 计算三个按钮的总宽度
     * 每个按钮宽度 = UI_BTN_WIDTH
     * 按钮之间有间距 = UI_BTN_SPACING
     * 总宽度 = 按钮1宽度 + 间距1 + 按钮2宽度 + 间距2 + 按钮3宽度
     * = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2 */
    uint32_t total_width = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2;

    /* Step 4: 计算按钮区域的起始X坐标（居中）
     * 起始X = (屏幕宽度 - 按钮总宽度) / 2
     * 这样三个按钮在屏幕上水平居中显示
     * 如果结果为负数，说明屏幕比按钮区域还小（异常情况） */
    uint32_t start_x = (ctx->screen_width - total_width) / 2;

    /* Step 5: 绘制底部工具栏背景
     * 比按钮区域稍大，上下各留5像素边距
     * 矩形范围：(0, btn_y-5) 到 (screen_width-1, btn_y+BTN_HEIGHT+5)
     * 使用UI_COLOR_BOTTOM_BAR定义的深色背景 */
    lcd_fill(0, btn_y - 5, ctx->screen_width - 1, btn_y + UI_BTN_HEIGHT + 5, UI_COLOR_BOTTOM_BAR);

    /* Step 6: 绘制CONFIG按钮（左）
     * 按钮位置：start_x 到 start_x + UI_BTN_WIDTH
     * 文字内容："CONFIG"
     * 文字颜色：UI_COLOR_TEXT（白色）
     * 文字X偏移：start_x + 15（居左偏移）
     * 文字Y偏移：btn_y + 10（垂直居中偏移） */
    lcd_fill(start_x, btn_y, start_x + UI_BTN_WIDTH, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + 15, btn_y + 10, "CONFIG", UI_COLOR_TEXT);

    /* Step 7: 绘制REFRESH按钮（中）
     * 按钮位置：第一个按钮右侧 + 间距
     * X范围：start_x + UI_BTN_WIDTH + UI_BTN_SPACING
     *       到 start_x + UI_BTN_WIDTH * 2 + UI_BTN_SPACING
     * 文字内容："REFRESH"
     * 文字颜色：UI_COLOR_PRIMARY（蓝色高亮）
     * 文字X偏移：start_x + UI_BTN_WIDTH + UI_BTN_SPACING + 18
     * REFRESH按钮使用高亮颜色，表示它是当前的主要操作 */
    lcd_fill(start_x + UI_BTN_WIDTH + UI_BTN_SPACING, btn_y,
             start_x + UI_BTN_WIDTH * 2 + UI_BTN_SPACING, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + UI_BTN_WIDTH + UI_BTN_SPACING + 18, btn_y + 10, "REFRESH", UI_COLOR_PRIMARY);

    /* Step 8: 绘制ABOUT按钮（右）
     * 按钮位置：第二个按钮右侧 + 间距
     * X范围：start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2
     *       到 start_x + UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2
     * 文字内容："ABOUT"
     * 文字颜色：UI_COLOR_TEXT（白色） */
    lcd_fill(start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2, btn_y,
             start_x + UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2 + 18, btn_y + 10, "ABOUT", UI_COLOR_TEXT);
}

/**
 * @brief 绘制返回按钮
 *
 * 在固定位置绘制返回按钮
 * 用于子屏幕返回上一级
 *
 * 按钮参数由ui_config.h定义：
 * - 位置：(UI_BACK_BTN_X, UI_BACK_BTN_Y)
 * - 尺寸：UI_BACK_BTN_W x UI_BACK_BTN_H
 * - 文字："< BACK"
 */
void ui_widgets_draw_back_button(void)
{
    /* Step 1: 绘制返回按钮背景矩形
     * 使用lcd_fill填充按钮区域
     * 矩形范围：(UI_BACK_BTN_X, UI_BACK_BTN_Y)
     *         到 (UI_BACK_BTN_X + UI_BACK_BTN_W, UI_BACK_BTN_Y + UI_BACK_BTN_H)
     * 背景色使用UI_COLOR_BUTTON */
    lcd_fill(UI_BACK_BTN_X, UI_BACK_BTN_Y,
             UI_BACK_BTN_X + UI_BACK_BTN_W, UI_BACK_BTN_Y + UI_BACK_BTN_H,
             UI_COLOR_BUTTON);

    /* Step 2: 绘制返回按钮文字
     * 文字内容："< BACK"
     * 位置：按钮内部居中偏移
     * X偏移：UI_BACK_BTN_X + 12
     * Y偏移：UI_BACK_BTN_Y + 8
     * 颜色：UI_COLOR_TEXT（白色） */
    lcd_draw_string_cn(UI_BACK_BTN_X + 12, UI_BACK_BTN_Y + 8, "< BACK", UI_COLOR_TEXT);
}

/**
 * @brief 绘制温湿度显示
 *
 * 在屏幕中央偏上位置显示温度和湿度数值
 *
 * 显示布局：
 * - Y坐标固定为UI_TEMP_HUMIDITY_Y
 * - X坐标为屏幕水平中央
 * - 温度和湿度分两行显示
 *
 * 第一行：TEMP: xx.x C
 * 第二行：HUM: xx.x %
 *
 * 标签（"TEMP:", "HUM:"）使用暗淡颜色
 * 数值使用高亮颜色
 *
 * @param temp 温度值（摄氏度）
 * @param humidity 湿度值（百分比）
 */
void ui_widgets_draw_temp_humidity(float temp, float humidity)
{
    /* Step 1: 获取UI上下文指针
     * 用于获取屏幕宽度以实现居中布局
     * 如果返回NULL，直接返回 */
    UIContext* ctx = ui_manager_get_context();
    if (!ctx) return;

    /* Step 2: 声明格式化字符串缓冲区
     * temp_str: 存储温度字符串，如"25.5 C"
     * hum_str: 存储湿度字符串，如"60.0 %"
     * 每个缓冲区32字节，足够存储格式化后的字符串 */
    char temp_str[32];
    char hum_str[32];

    /* Step 3: 格式化温度字符串
     * "%.1f C" 表示：
     *   %.1f - 浮点数，保留1位小数
     *   C - 摄氏度单位
     * 例如：temp=25.5 -> "25.5 C" */
    snprintf(temp_str, sizeof(temp_str), "%.1f C", temp);

    /* Step 4: 格式化湿度字符串
     * "%.1f %%" 表示：
     *   %.1f - 浮点数，保留1位小数
     *   %% - 转义的百分号字符（输出为"%"）
     * 例如：humidity=60.0 -> "60.0 %" */
    snprintf(hum_str, sizeof(hum_str), "%.1f %%", humidity);

    /* Step 5: 计算屏幕中央X坐标
     * 屏幕宽度 / 2 = 屏幕中央 */
    uint32_t center_x = ctx->screen_width / 2;

    /* Step 6: 获取固定的Y坐标
     * 从配置中获取垂直位置
     * UI_TEMP_HUMIDITY_Y定义了显示区域的Y坐标 */
    uint32_t y = UI_TEMP_HUMIDITY_Y;

    /* Step 7: 绘制温度标签"TEMP:"
     * 位置：中央左侧，center_x - 50
     * 颜色：UI_COLOR_TEXT_DIM（暗淡灰色）
     * 标签使用暗淡颜色，表示这是描述性文字 */
    lcd_draw_string_cn(center_x - 50, y, "TEMP:", UI_COLOR_TEXT_DIM);

    /* Step 8: 绘制温度数值
     * 位置：中央偏右，center_x + 20
     * 颜色：UI_COLOR_PRIMARY（高亮蓝色）
     * 数值使用高亮颜色，表示这是需要关注的数据 */
    lcd_draw_string_cn(center_x + 20, y, temp_str, UI_COLOR_PRIMARY);

    /* Step 9: 绘制湿度标签"HUM:"
     * 位置：温度标签下方，y + 18（行间距18像素）
     * 颜色：UI_COLOR_TEXT_DIM（暗淡灰色） */
    lcd_draw_string_cn(center_x - 50, y + 18, "HUM:", UI_COLOR_TEXT_DIM);

    /* Step 10: 绘制湿度数值
     * 位置：湿度标签下方，y + 18 + 18 = y + 36
     * 颜色：UI_COLOR_PRIMARY（高亮蓝色） */
    lcd_draw_string_cn(center_x + 20, y + 18, hum_str, UI_COLOR_PRIMARY);
}

/**
 * @brief 绘制通用按钮
 *
 * 在指定位置绘制一个带文字的按钮
 * 按钮背景为矩形，文字居中显示
 *
 * 绘制步骤：
 * 1. 使用lcd_fill绘制按钮背景
 * 2. 计算文字居中位置
 * 3. 使用lcd_draw_string_cn绘制文字
 *
 * 文字定位：
 * - 文字宽度 = strlen(text) * 8
 * - X居中 = x + (w - text_width) / 2
 * - Y居中 = y + (h - 16) / 2
 *
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param w 按钮宽度
 * @param h 按钮高度
 * @param text 按钮文字
 * @param text_color 文字颜色
 */
void ui_widgets_draw_button(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                           const char *text, uint32_t text_color)
{
    /* Step 1: 绘制按钮背景矩形
     * 矩形范围：(x, y) 到 (x + w, y + h)
     * 使用UI_COLOR_BUTTON作为背景色
     * 这是一个深灰蓝色，给按钮提供视觉边界 */
    lcd_fill(x, y, x + w, y + h, UI_COLOR_BUTTON);

    /* Step 2: 计算文字的居中X坐标
     * 文字宽度 = strlen(text) * 8（每个字符8像素）
     * 居中公式：X = 按钮X + (按钮宽度 - 文字宽度) / 2
     * 减号前后的括号确保先做减法再做除法
     * 如果文字比按钮宽，计算结果会小于按钮X坐标（文字溢出） */
    uint32_t text_x = x + (w - strlen(text) * 8) / 2;

    /* Step 3: 计算文字的居中Y坐标
     * 文字高度固定为16像素（中文字符高度）
     * 居中公式：Y = 按钮Y + (按钮高度 - 16) / 2
     * 这确保文字在按钮内垂直居中 */
    uint32_t text_y = y + (h - 16) / 2;

    /* Step 4: 绘制按钮文字
     * lcd_draw_string_cn(x, y, text, color)
     * x, y: 文字左上角坐标（居中计算后）
     * text: 要绘制的字符串
     * color: 传入的文字颜色参数 */
    lcd_draw_string_cn(text_x, text_y, text, text_color);
}

/**
 * @brief 检测坐标是否在按钮范围内
 *
 * 执行矩形碰撞检测
 * 判断给定的触摸坐标是否落在指定矩形区域内
 *
 * 使用左闭右开区间：
 * - X范围：[btn_x, btn_x + btn_w)
 * - Y范围：[btn_y, btn_y + btn_h)
 *
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @param btn_x 按钮左上角X坐标
 * @param btn_y 按钮左上角Y坐标
 * @param btn_w 按钮宽度
 * @param btn_h 按钮高度
 * @return true表示坐标在按钮范围内
 */
bool ui_widgets_touch_in_button(int x, int y, uint32_t btn_x, uint32_t btn_y,
                               uint32_t btn_w, uint32_t btn_h)
{
    /* 矩形碰撞检测逻辑：
     * 检查点(x, y)是否在矩形[btn_x, btn_x+btn_w) x [btn_y, btn_y+btn_h)内
     *
     * X坐标条件：
     * - x >= btn_x：点的X不小于矩形左边界
     * - x <= btn_x + btn_w：点的X不大于矩形右边界（但实际用<=，是闭区间）
     *
     * Y坐标条件：
     * - y >= btn_y：点的Y不小于矩形上边界
     * - y <= btn_y + btn_h：点的Y不大于矩形下边界（但实际用<=，是闭区间）
     *
     * 注意：使用int强制转换处理负坐标情况
     * 因为某些触摸芯片可能报告负数偏移
     *
     * 返回值：
     * - true：点(x, y)在矩形内，触摸命中按钮
     * - false：点(x, y)在矩形外，触摸未命中按钮 */
    return (x >= (int)btn_x && x <= (int)(btn_x + btn_w) &&
            y >= (int)btn_y && y <= (int)(btn_y + btn_h));
}
