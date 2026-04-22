/**
 * @file button.c
 * @brief 按钮组件实现
 *
 * 实现Button组件的创建、配置和交互功能
 * 按钮是最常用的交互组件，支持状态变化、颜色配置和点击回调
 */

#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "../core/ui_config.h"
#include "button.h"

/**
 * @brief 创建按钮组件实现
 *
 * 初始化按钮结构体的所有成员
 * 包括基类初始化、文本复制、颜色设置和回调初始化
 *
 * 初始化步骤：
 * 1. 调用widget_init初始化Widget基类
 * 2. 复制文本到按钮结构体
 * 3. 设置默认颜色值
 * 4. 初始化回调为NULL
 * 5. 设置draw和on_touch函数指针
 *
 * @param btn 按钮指针
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 宽度
 * @param height 高度
 * @param text 显示文本
 */
void button_create(Button* btn, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text)
{
    /* Step 1: 调用widget_init初始化Widget基类
     * 传入按钮类型WIDGET_TYPE_BUTTON
     * 这会设置基类的：type, x, y, width, height, state, visible, needs_redraw
     * 具体见widget_init函数详解 */
    widget_init(&btn->base, WIDGET_TYPE_BUTTON, x, y, width, height);

    /* Step 2: 复制按钮显示文本
     * 使用strncpy安全复制字符串
     * sizeof(btn->text) - 1 确保最后保留一个字节给结束符'\0'
     * 按钮文本最大支持31个字符（text[32]的31+1结束符） */
    strncpy(btn->text, text, sizeof(btn->text) - 1);

    /* Step 3: 设置按钮文字颜色为白色
     * UI_COLOR_TEXT定义在ui_config.h中，值为0x00FFFFFF
     * 格式为0x00RRGGBB，0x00表示Alpha通道（未使用） */
    btn->text_color = UI_COLOR_TEXT;

    /* Step 4: 设置按钮正常状态背景色
     * 使用ui_config.h中定义的UI_COLOR_BUTTON
     * 这是一个深灰蓝色：0x00334455 */
    btn->bg_color = UI_COLOR_BUTTON;

    /* Step 5: 设置按钮按下状态的背景色
     * 按下状态使用稍亮的颜色来区分
     * 0x00556677 相比默认背景色0x00334455 更亮一些
     * 这种颜色对比让用户能感受到按钮被按下了 */
    btn->pressed_bg_color = 0x00556677;

    /* Step 6: 初始化回调函数指针为NULL
     * 初始时按钮没有绑定任何回调
     * 如果不设置回调，按钮按下释放后不会有任何响应
     * 需要使用button_set_callback来绑定回调 */
    btn->callback = NULL;

    /* Step 7: 设置Widget的绘制函数指针
     * 指向button_draw函数
     * 当widget_draw被调用时，会执行button_draw
     * 这是C语言实现多态的方式（函数指针） */
    btn->base.draw = button_draw;

    /* Step 8: 设置Widget的触摸回调函数指针
     * 指向button_on_touch函数
     * 当触摸事件发生在按钮范围内时会调用此函数
     * 用于处理按钮的按下和释放逻辑 */
    btn->base.on_touch = button_on_touch;

    /* Step 9: 设置Widget的点击测试函数指针为NULL
     * 使用默认的widget_contains矩形检测
     * 如果需要自定义形状（如圆形按钮），可以设置此指针 */
    btn->base.contains = NULL;
}

/**
 * @brief 设置按钮文本实现
 *
 * 修改按钮显示文本，使用strncpy安全复制
 * 复制完成后标记按钮需要重绘
 *
 * @param btn 按钮指针
 * @param text 新文本
 */
void button_set_text(Button* btn, const char* text)
{
    /* Step 1: 使用strncpy复制新文本到按钮结构体
     * sizeof(btn->text) - 1 确保文本不会超出缓冲区
     * strncpy会在达到指定长度或遇到'\0'时停止复制 */
    strncpy(btn->text, text, sizeof(btn->text) - 1);

    /* Step 2: 标记按钮需要重绘
     * 文本改变后必须更新屏幕显示
     * widget_mark_needs_redraw设置needs_redraw为true
     * 下次UI主循环检测到此标志会调用button_draw重新绘制按钮 */
    widget_mark_needs_redraw(&btn->base);
}

/**
 * @brief 设置按钮颜色实现
 *
 * 同时设置正常状态背景、按压状态背景和文字颜色
 * 颜色格式为0x00RRGGBB
 *
 * @param btn 按钮指针
 * @param normal_bg 正常状态背景色
 * @param pressed_bg 按下状态背景色
 * @param text_col 文字颜色
 */
void button_set_colors(Button* btn, uint32_t normal_bg, uint32_t pressed_bg, uint32_t text_col)
{
    /* Step 1: 设置正常状态的背景颜色
     * 用于按钮未被按下时的外观
     * 传入的参数格式为0x00RRGGBB */
    btn->bg_color = normal_bg;

    /* Step 2: 设置按下状态的背景颜色
     * 用于按钮被按下时的外观
     * 通常设置为比正常状态更亮的颜色以提供视觉反馈 */
    btn->pressed_bg_color = pressed_bg;

    /* Step 3: 设置按钮文字颜色
     * 控制按钮上文字的显示颜色
     * 可以与背景色形成对比以保证可读性 */
    btn->text_color = text_col;

    /* Step 4: 标记按钮需要重绘
     * 颜色变化后需要更新屏幕显示
     * UI主循环会调用button_draw重新绘制按钮 */
    widget_mark_needs_redraw(&btn->base);
}

/**
 * @brief 设置按钮回调实现
 *
 * 绑定点击事件回调函数
 * 回调在用户按下并释放按钮后触发
 *
 * @param btn 按钮指针
 * @param callback 回调函数
 */
void button_set_callback(Button* btn, ButtonCallback callback)
{
    /* 直接将回调函数指针赋值给按钮的callback字段
     * callback是一个函数指针，类型为void (*)(Button*, UIContext*)
     * 当用户点击按钮并释放后，会调用此回调函数
     * 传入NULL可以清除回调，使按钮不再响应点击 */
    btn->callback = callback;
}

/**
 * @brief 按钮绘制实现
 *
 * 根据当前状态绘制按钮背景和文字
 * 状态由Widget的state字段决定
 *
 * 绘制步骤：
 * 1. 根据state选择背景色（正常或按下）
 * 2. 使用lcd_fill绘制矩形背景
 * 3. 计算文字的居中位置
 * 4. 调用lcd_draw_string_cn绘制文字
 *
 * 文字定位计算：
 * - 文字宽度 ≈ text_len * 8（每个中文字符8像素宽）
 * - text_x = x + (width - text_len * 8) / 2
 * - text_y = y + (height - 16) / 2（中文高度16像素）
 *
 * @param w Widget指针
 * @param ctx UI上下文
 */
void button_draw(Widget* w, UIContext* ctx)
{
    /* Step 0: 标记ctx参数未使用
     * UI上下文在此函数中不需要，用于函数签名兼容性 */
    (void)ctx;

    /* Step 1: 将Widget指针转换为Button指针
     * 由于C语言没有继承机制，需要手动进行类型转换
     * Widget是Button结构体的第一个成员，所以地址相同
     * 这种转换在UI系统中很常见（类似C++的基类指针转派生类指针） */
    Button* btn = (Button*)w;

    /* Step 2: 根据按钮状态选择背景颜色
     * 如果当前状态是按下(WIDGET_STATE_PRESSED)
     * 使用pressed_bg_color（按下状态的颜色）
     * 否则使用bg_color（正常状态的背景色）
     * 这实现按钮按下时颜色变化的视觉效果 */
    uint32_t bg_color = (w->state == WIDGET_STATE_PRESSED) ? btn->pressed_bg_color : btn->bg_color;

    /* Step 3: 绘制按钮背景矩形
     * lcd_fill的参数：(x1, y1, x2, y2, color)
     * (w->x, w->y) 是矩形左上角
     * (w->x + w->width, w->y + w->height) 是矩形右下角
     * 这里使用右上角坐标形式，即从(x1,y1)到(x2,y2)
     * 注意：是"到"右下角，但不包括右下角那个像素 */
    lcd_fill(w->x, w->y, w->x + w->width, w->y + w->height, bg_color);

    /* Step 4: 计算按钮文本的长度
     * 初始化计数器为0
     * 遍历text数组，计算字符数量
     * 同时确保不超过缓冲区大小（sizeof(btn->text)）
     * text_len最终等于字符串中的字符数（不包括结束符） */
    uint32_t text_len = 0;
    while (btn->text[text_len] && text_len < sizeof(btn->text)) {
        text_len++;
    }

    /* Step 5: 计算文字的居中X坐标
     * 文字宽度 = text_len * 8（每个中文字符占8像素宽度）
     * 居中公式：X = 按钮X + (按钮宽度 - 文字宽度) / 2
     * 这样文字会在按钮水平方向上居中显示
     * 如果文字比按钮宽，text_x会小于按钮X（即文字会溢出） */
    uint32_t text_x = w->x + (w->width - text_len * 8) / 2;

    /* Step 6: 计算文字的居中Y坐标
     * 文字高度固定为16像素（中文字符高度）
     * 居中公式：Y = 按钮Y + (按钮高度 - 16) / 2
     * 这样文字会在按钮垂直方向上居中显示 */
    uint32_t text_y = w->y + (w->height - 16) / 2;

    /* Step 7: 在计算出的位置上绘制按钮文字
     * lcd_draw_string_cn参数：(x, y, text, color)
     * x, y 是文字左上角起始坐标
     * text 是要绘制的字符串
     * color 是文字颜色（使用btn->text_color） */
    lcd_draw_string_cn(text_x, text_y, btn->text, btn->text_color);
}

/**
 * @brief 按钮触摸处理实现
 *
 * 处理按钮的按下和释放事件
 * 采用状态机模式：
 * - 按下时切换到PRESSED状态
 * - 释放时如果之前是PRESSED，触发回调并恢复状态
 *
 * 点击判定规则：
 * 必须在按钮范围内按下并释放，才算一次有效点击
 * （实际上由UI管理器的触摸分发保证-release时的位置检测）
 *
 * @param w Widget指针
 * @param ctx UI上下文
 * @param x 触摸X坐标（未使用）
 * @param y 触摸Y坐标（未使用）
 * @param pressed true按下，false释放
 */
void button_on_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed)
{
    /* Step 0: 标记未使用的参数
     * x, y坐标在此函数中未使用
     * 因为我们只关心是否在按钮范围内（由UI管理器保证）
     * 但函数签名需要这些参数以匹配Widget的on_touch类型 */
    (void)x;
    (void)y;

    /* Step 1: 将Widget指针转换为Button指针
     * 与button_draw中相同的类型转换逻辑 */
    Button* btn = (Button*)w;

    /* Step 2: 根据pressed参数判断是按下事件还是释放事件
     * pressed == true 表示用户刚刚按下按钮
     * pressed == false 表示用户刚刚释放按钮 */
    if (pressed) {
        /* Step 2a: 处理按钮按下事件
         *
         * 调用widget_set_state将按钮状态设置为按下状态
         * WIDGET_STATE_PRESSED会让按钮在重绘时使用不同的背景色
         * 这提供了视觉反馈，告诉用户按钮已被按下 */
        widget_set_state(w, WIDGET_STATE_PRESSED);
    } else {
        /* Step 2b: 处理按钮释放事件
         *
         * 当用户释放按钮时执行以下判断：
         * 1. 检查按钮之前是否处于按下状态
         *    - 如果是，说明这是一次有效的点击流程（按下->释放）
         *    - 如果否，可能是用户在按钮范围外按下，然后滑动到按钮内释放
         * 2. 检查是否设置了回调函数
         *    - 如果设置了回调，执行回调函数
         *    - 这实现了按钮点击的业务逻辑
         * 3. 无论是否触发回调，都要恢复按钮状态为正常状态
         *    - 因为释放后按钮不再处于按下状态 */
        if (w->state == WIDGET_STATE_PRESSED && btn->callback) {
            /* 调用用户设置的回调函数
             * 传入按钮指针和UI上下文
             * 回调函数中可以使用这些参数进行业务处理
             * 例如：切换屏幕、更新数据等 */
            btn->callback(btn, ctx);
        }

        /* 释放后恢复按钮为正常状态
         * 这样按钮的视觉外观会恢复正常 */
        widget_set_state(w, WIDGET_STATE_NORMAL);
    }
}
