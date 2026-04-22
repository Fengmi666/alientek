/**
 * @file label.c
 * @brief 文本标签组件实现
 *
 * 实现Label组件的创建、配置和绘制功能
 * Label是用于显示静态文本的组件，不处理触摸事件
 */

#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "label.h"

/**
 * @brief 创建标签组件实现
 *
 * 初始化标签结构体的所有成员
 *
 * 初始化步骤：
 * 1. 调用widget_init初始化Widget基类
 * 2. 复制文本或置空
 * 3. 设置默认颜色和对齐方式
 * 4. 设置draw函数指针
 *
 * @param lbl 标签指针
 * @param x X坐标
 * @param y Y坐标
 * @param width 宽度
 * @param height 高度
 * @param text 显示文本，NULL时为空字符串
 */
void label_create(Label* lbl, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text)
{
    /* Step 1: 调用widget_init初始化Widget基类
     * 传入标签类型WIDGET_TYPE_LABEL
     * 设置基类的通用属性：type, x, y, width, height, state, visible, needs_redraw
     * 具体初始化内容见widget_init函数详解 */
    widget_init(&lbl->base, WIDGET_TYPE_LABEL, x, y, width, height);

    /* Step 2: 设置标签显示文本
     * 判断text参数是否有效
     * 如果有效（text != NULL），使用strncpy安全复制文本
     * 如果无效（text == NULL），设置空字符串（仅包含结束符） */
    if (text) {
        /* 使用strncpy复制文本字符串
         * sizeof(lbl->text) - 1 确保保留一个字节给结束符'\0'
         * 最大支持63个字符（text[64]的63+1结束符） */
        strncpy(lbl->text, text, sizeof(lbl->text) - 1);
    } else {
        /* 如果传入NULL，设置空字符串
         * text[0] = '\0' 表示空字符串的结束符 */
        lbl->text[0] = '\0';
    }

    /* Step 3: 设置标签默认文字颜色
     * 0x00FFFFFF 表示白色（RGB: 255, 255, 255）
     * 格式为0x00RRGGBB，0x00是Alpha通道（保留） */
    lbl->text_color = 0x00FFFFFF;

    /* Step 4: 设置标签默认对齐方式为居中
     * LABEL_ALIGN_CENTER = 1，表示文字水平居中
     * 其他选项还有：LABEL_ALIGN_LEFT (0) 和 LABEL_ALIGN_RIGHT (2) */
    lbl->align = LABEL_ALIGN_CENTER;

    /* Step 5: 设置Widget的绘制函数指针
     * 指向label_draw函数
     * 当widget_draw被调用时，会执行label_draw
     * 这是C语言通过函数指针实现多态的方式 */
    lbl->base.draw = label_draw;

    /* Step 6: 设置Widget的触摸回调函数指针为NULL
     * Label是纯展示组件，不处理触摸事件
     * 设置为NULL表示不响应任何触摸 */
    lbl->base.on_touch = NULL;

    /* Step 7: 设置Widget的点击测试函数指针为NULL
     * 使用默认的widget_contains矩形检测
     * 因为Label不处理触摸，所以这个函数不会被调用 */
    lbl->base.contains = NULL;
}

/**
 * @brief 设置标签文本实现
 *
 * 修改显示文本并标记需要重绘
 *
 * @param lbl 标签指针
 * @param text 新文本
 */
void label_set_text(Label* lbl, const char* text)
{
    /* Step 1: 判断text参数是否有效
     * 如果有效，使用strncpy复制新文本
     * 如果无效，设置空字符串 */
    if (text) {
        /* 安全复制字符串到标签的文本缓冲区
         * strncpy会在达到指定长度或遇到'\0'时停止 */
        strncpy(lbl->text, text, sizeof(lbl->text) - 1);
    } else {
        /* 设置空字符串 */
        lbl->text[0] = '\0';
    }

    /* Step 2: 标记标签需要重绘
     * 文本改变后必须更新屏幕显示
     * widget_mark_needs_redraw设置needs_redraw为true
     * 下次UI主循环检测到此标志会调用label_draw重新绘制 */
    widget_mark_needs_redraw(&lbl->base);
}

/**
 * @brief 设置标签颜色实现
 *
 * @param lbl 标签指针
 * @param color 颜色值，格式0x00RRGGBB
 */
void label_set_color(Label* lbl, uint32_t color)
{
    /* Step 1: 直接设置标签的文字颜色
     * 颜色值格式为0x00RRGGBB
     * 例如：0x00FF0000 是纯红色 */
    lbl->text_color = color;

    /* Step 2: 标记标签需要重绘
     * 颜色变化后需要更新屏幕显示 */
    widget_mark_needs_redraw(&lbl->base);
}

/**
 * @brief 设置标签对齐方式实现
 *
 * @param lbl 标签指针
 * @param align 对齐方式：LABEL_ALIGN_LEFT(0), LABEL_ALIGN_CENTER(1), LABEL_ALIGN_RIGHT(2)
 */
void label_set_align(Label* lbl, uint32_t align)
{
    /* Step 1: 直接设置标签的对齐方式
     * 0 = 左对齐，文字靠标签区域左边缘
     * 1 = 居中对齐，文字在标签区域水平居中
     * 2 = 右对齐，文字靠标签区域右边缘 */
    lbl->align = align;

    /* Step 2: 标记标签需要重绘
     * 对齐方式变化后需要重新计算文字位置并绘制 */
    widget_mark_needs_redraw(&lbl->base);
}

/**
 * @brief 标签绘制实现
 *
 * 根据对齐方式计算文字位置并绘制
 *
 * 文字宽度计算：每个字符按8像素计算
 * 对齐计算：
 * - 左对齐：text_x = x
 * - 居中：text_x = x + (width - text_len * 8) / 2
 * - 右对齐：text_x = x + width - text_len * 8
 * 垂直方向始终居中：text_y = y + (height - 16) / 2
 *
 * @param w Widget指针
 * @param ctx UI上下文
 */
void label_draw(Widget* w, UIContext* ctx)
{
    /* Step 0: 标记ctx参数未使用
     * UI上下文在此函数中不需要，用于函数签名兼容性 */
    (void)ctx;

    /* Step 1: 将Widget指针转换为Label指针
     * 由于C语言没有继承机制，需要手动进行类型转换
     * Widget是Label结构体的第一个成员，所以地址相同
     * 这种转换在UI系统中很常见（类似C++的基类指针转派生类指针） */
    Label* lbl = (Label*)w;

    /* Step 2: 计算标签文本的长度
     * 初始化计数器为0
     * 遍历text数组，统计字符数量
     * 同时确保不超过缓冲区大小（sizeof(lbl->text)）
     * text_len最终等于字符串中的字符数（不包括结束符） */
    uint32_t text_len = 0;
    while (lbl->text[text_len] && text_len < sizeof(lbl->text)) {
        text_len++;
    }

    /* Step 3: 根据对齐方式计算文字的X坐标
     * 文字宽度 = text_len * 8（每个中文字符占8像素宽度）
     *
     * 三种对齐方式的计算公式：
     * - 左对齐：文字从标签左边界开始，text_x = w->x
     * - 居中：文字在标签内水平居中
     * - 右对齐：文字结尾对准标签右边界 */
    uint32_t text_x;
    if (lbl->align == LABEL_ALIGN_LEFT) {
        /* 左对齐：文字左上角X坐标等于标签的X坐标
         * 文字从标签最左边开始显示 */
        text_x = w->x;
    } else if (lbl->align == LABEL_ALIGN_RIGHT) {
        /* 右对齐：文字右上角X坐标等于标签右边界
         * 文字右下角 = 标签右边界，即 w->x + w->width
         * text_x = 文字右下角 - 文字宽度 = w->x + w->width - text_len * 8 */
        text_x = w->x + w->width - text_len * 8;
    } else {
        /* 居中对齐（默认情况）
         * 文字中心点对准标签中心点
         * 文字起始X = 标签X + (标签宽度 - 文字宽度) / 2 */
        text_x = w->x + (w->width - text_len * 8) / 2;
    }

    /* Step 4: 计算文字的Y坐标（垂直居中）
     * 文字高度固定为16像素（中文字符高度）
     * Y坐标计算公式：Y = 标签Y + (标签高度 - 16) / 2
     * 这样无论标签高度多少，文字都会在垂直方向上居中 */
    uint32_t text_y = w->y + (w->height - 16) / 2;

    /* Step 5: 调用LCD驱动绘制文字
     * lcd_draw_string_cn参数：(x, y, text, color)
     * x, y 是文字左上角起始坐标
     * text 是要绘制的字符串
     * color 是文字颜色（使用lbl->text_color） */
    lcd_draw_string_cn(text_x, text_y, lbl->text, lbl->text_color);
}
