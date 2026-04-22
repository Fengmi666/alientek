/**
 * @file statusbar.c
 * @brief 状态栏组件实现
 *
 * 实现StatusBar组件的创建、配置、绘制和更新时间功能
 * StatusBar是一个复合组件，内部包含三个Label子组件
 */

#include <string.h>
#include <time.h>
#include "../../bsp/lcd/lcd.h"
#include "../core/ui_config.h"
#include "statusbar.h"

/**
 * @brief 创建状态栏组件实现
 *
 * 初始化状态栏的所有组成部分
 * 包括基类Widget和三个子Label组件
 *
 * 初始化步骤：
 * 1. 调用widget_init初始化基类
 * 2. 创建标题标签："CAR"，蓝色
 * 3. 创建时间标签："00:00"，白色，居中
 * 4. 创建电量标签："85%"，白色
 * 5. 初始化默认数据值
 * 6. 设置draw函数指针
 *
 * @param sb 状态栏指针
 * @param x X坐标
 * @param y Y坐标
 * @param width 宽度
 */
void statusbar_create(StatusBar* sb, uint32_t x, uint32_t y, uint32_t width)
{
    /* Step 1: 调用widget_init初始化Widget基类
     * 传入状态栏类型WIDGET_TYPE_STATUSBAR
     * 设置基类的通用属性
     * 高度使用UI_STATUS_BAR_HEIGHT配置值 */
    widget_init(&sb->base, WIDGET_TYPE_STATUSBAR, x, y, width, UI_STATUS_BAR_HEIGHT);

    /* Step 2: 创建标题Label组件
     * 显示文本："CAR"
     * 位置：状态栏左上角，x偏移5，y=8
     * 尺寸：30x16
     * 使用label_create初始化 */
    label_create(&sb->title, x + 5, 8, 30, 16, "CAR");

    /* Step 3: 设置标题文字颜色为主色调（蓝色）
     * UI_COLOR_PRIMARY 定义为 0x0000A0FF（蓝色）
     * 使标题在状态栏中更加醒目 */
    sb->title.text_color = UI_COLOR_PRIMARY;

    /* Step 4: 创建时间Label组件
     * 显示文本："00:00"（初始化时显示）
     * 位置：状态栏水平中央，y=8
     * 尺寸：50x16（足够显示"HH:MM"格式）
     * 使用width/2 - 20使时间大致居中 */
    label_create(&sb->time_label, width / 2 - 20, 8, 50, 16, "00:00");

    /* Step 5: 设置时间Label的文字颜色为白色
     * UI_COLOR_TEXT 定义为 0x00FFFFFF */
    sb->time_label.text_color = UI_COLOR_TEXT;

    /* Step 6: 设置时间Label的对齐方式为居中
     * LABEL_ALIGN_CENTER = 1
     * 时间文字在标签内水平居中 */
    sb->time_label.align = LABEL_ALIGN_CENTER;

    /* Step 7: 创建电量Label组件
     * 首先格式化电量字符串
     * 显示格式："85%"（数字+百分号）
     * 使用snprintf安全格式化，确保不会溢出 */
    char batt_str[16];
    snprintf(batt_str, sizeof(batt_str), "%d%%", 85);

    /* Step 8: 创建电量Label
     * 位置：状态栏右边缘，x = width - 40
     * y=8，尺寸35x16 */
    label_create(&sb->battery_label, width - 40, 8, 35, 16, batt_str);

    /* Step 9: 设置电量Label的文字颜色为白色 */
    sb->battery_label.text_color = UI_COLOR_TEXT;

    /* Step 10: 初始化传感器数据存储
     * temperature: 温度值（摄氏度），默认25.0 */
    sb->data.temperature = 25.0f;

    /* Step 11: 初始化湿度值（百分比），默认60.0 */
    sb->data.humidity = 60.0f;

    /* Step 12: 初始化电池电量（0-100），默认85% */
    sb->data.battery_level = 85;

    /* Step 13: 初始化上次分钟值为-1
     * 这个值用于时间更新优化
     * 初始化为-1确保首次一定会更新时间显示
     * 因为实际的分钟值不会是-1 */
    sb->last_minute = -1;

    /* Step 14: 设置Widget的绘制函数指针
     * 指向statusbar_draw函数
     * 负责绘制整个状态栏及其所有子组件 */
    sb->base.draw = statusbar_draw;

    /* Step 15: 设置Widget的触摸回调函数指针为NULL
     * 状态栏不处理触摸事件（只显示信息） */
    sb->base.on_touch = NULL;

    /* Step 16: 设置Widget的点击测试函数指针为NULL
     * 状态栏不响应触摸 */
    sb->base.contains = NULL;
}

/**
 * @brief 设置状态栏数据实现
 *
 * 更新内部存储的传感器数据
 * 并标记需要重绘以显示新数据
 *
 * @param sb 状态栏指针
 * @param temp 温度值（摄氏度）
 * @param humidity 湿度值（百分比）
 * @param battery 电量百分比（0-100）
 */
void statusbar_set_data(StatusBar* sb, float temp, float humidity, int battery)
{
    /* Step 1: 更新温度值
     * 将传入的temp参数保存到状态栏数据结构中
     * 这个值会被用于温湿度显示（如果状态栏包含这部分UI） */
    sb->data.temperature = temp;

    /* Step 2: 更新湿度值
     * 将传入的humidity参数保存到状态栏数据结构中 */
    sb->data.humidity = humidity;

    /* Step 3: 更新电池电量
     * 将传入的battery参数保存到状态栏数据结构中
     * 值为0-100的百分比 */
    sb->data.battery_level = battery;

    /* Step 4: 标记状态栏需要重绘
     * 数据变化后需要更新屏幕显示
     * 下次UI主循环会调用statusbar_draw重新绘制 */
    widget_mark_needs_redraw(&sb->base);
}

/**
 * @brief 更新时间显示实现
 *
 * 获取当前系统时间
 * 仅当分钟数发生变化时才更新时间标签
 * 这种优化避免了在同一分钟内频繁更新
 *
 * 使用last_minute记录上次更新的分钟值
 * 初始化为-1确保首次一定会更新
 *
 * @param sb 状态栏指针
 */
void statusbar_update_time(StatusBar* sb)
{
    /* Step 1: 声明时间相关的变量
     * time_t 是标准库的时间类型，用于存储时间戳
     * struct tm 是分解后的时间结构体，包含年、月、日、时、分、秒等字段
     * time_str 用于存储格式化后的时间字符串 */
    time_t now;
    struct tm* tm_info;
    char time_str[16] = {0};

    /* Step 2: 获取当前系统时间
     * time()函数获取自1970年1月1日以来的秒数
     * &now 是输出参数，函数将结果写入now变量 */
    time(&now);

    /* Step 3: 将时间戳转换为分解后的时间结构体
     * localtime()将time_t转换为本地时间的struct tm
     * 返回指向struct tm的指针
     * tm_info->tm_hour 表示小时（0-23）
     * tm_info->tm_min 表示分钟（0-59） */
    tm_info = localtime(&now);

    /* Step 4: 检查分钟数是否发生变化
     * 如果当前分钟数与上次更新时不同（sb->last_minute != tm_info->tm_min）
     * 则需要更新时间显示
     * 这种优化避免了每秒都重绘时间标签 */
    if (sb->last_minute != tm_info->tm_min) {
        /* Step 4a: 更新记录的上次分钟值
         * 为下次比较做准备 */
        sb->last_minute = tm_info->tm_min;

        /* Step 4b: 格式化时间字符串
         * 使用snprintf安全格式化
         * "%02d:%02d" 表示：
         *   %02d - 两位十进制数，不足两位时前导0
         *   : - 分隔符
         * tm_info->tm_hour 是小时（0-23）
         * tm_info->tm_min 是分钟（0-59）
         * 例如：14:05, 08:30 */
        snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);

        /* Step 4c: 更新时间Label的显示文本
         * 调用label_set_text会同时更新文本和标记需要重绘
         * 下次绘制时时间Label会显示新的时间 */
        label_set_text(&sb->time_label, time_str);
    }
    /* 如果分钟数没变，什么都不做（节省计算和绘制资源） */
}

/**
 * @brief 状态栏绘制实现
 *
 * 绘制状态栏的完整内容
 * 包括背景和所有子组件
 *
 * 绘制顺序：
 * 1. 绘制背景矩形
 * 2. 绘制标题Label
 * 3. 更新时间（如果需要）
 * 4. 绘制时间Label
 * 5. 更新电量文本
 * 6. 绘制电量Label
 *
 * @param w Widget指针
 * @param ctx UI上下文
 */
void statusbar_draw(Widget* w, UIContext* ctx)
{
    /* Step 0: 标记ctx参数未使用
     * UI上下文在此函数中不需要，用于函数签名兼容性 */
    (void)ctx;

    /* Step 1: 将Widget指针转换为StatusBar指针
     * 类型转换，因为C语言没有继承机制
     * Widget是StatusBar结构体的第一个成员，地址相同 */
    StatusBar* sb = (StatusBar*)w;

    /* Step 2: 获取状态栏的高度和Y坐标
     * 从配置中获取状态栏高度
     * 从Widget中获取Y坐标（可能不是0，因为状态栏不一定从屏幕顶部开始） */
    uint32_t bar_height = UI_STATUS_BAR_HEIGHT;
    uint32_t bar_y = w->y;

    /* Step 3: 绘制状态栏背景矩形
     * 使用lcd_fill绘制背景
     * 矩形范围：(w->x, bar_y) 到 (w->x + w->width, bar_y + bar_height)
     * 使用UI_COLOR_STATUS_BAR定义的深色背景
     * 覆盖整个状态栏区域 */
    lcd_fill(w->x, bar_y, w->x + w->width, bar_y + bar_height, UI_COLOR_STATUS_BAR);

    /* Step 4: 绘制标题Label
     * 调用label_draw绘制"CAR"标题
     * 标题使用蓝色高亮显示（前面设置的text_color）
     * 标题位于状态栏左边缘 */
    label_draw(&sb->title.base, ctx);

    /* Step 5: 更新时间显示（如果需要）
     * 调用statusbar_update_time检查是否需要更新时间
     * 该函数内部会判断分钟数是否变化
     * 如果变化，会更新time_label的文本
     * 注意：只是更新文本，不绘制（绘制在下一步） */
    statusbar_update_time(sb);

    /* Step 6: 绘制时间Label
     * 调用label_draw绘制当前时间
     * 时间会显示在状态栏中央
     * 格式为"HH:MM"（24小时制） */
    label_draw(&sb->time_label.base, ctx);

    /* Step 7: 格式化电量字符串
     * 使用snprintf将电量值格式化为"XX%"字符串
     * 例如：battery_level=85时，batt_str="85%"
     * 使用sb->data.battery_level获取当前电量 */
    char batt_str[16];
    snprintf(batt_str, sizeof(batt_str), "%d%%", sb->data.battery_level);

    /* Step 8: 更新电量Label的文本
     * 调用label_set_text更新显示内容
     * 这会同时更新文本并标记需要重绘
     * 为下一步绘制做准备 */
    label_set_text(&sb->battery_label, batt_str);

    /* Step 9: 绘制电量Label
     * 调用label_draw绘制当前电量
     * 电量显示在状态栏右边缘
     * 格式为"XX%" */
    label_draw(&sb->battery_label.base, ctx);
}
