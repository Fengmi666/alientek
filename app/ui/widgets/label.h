/**
 * @file label.h
 * @brief 文本标签组件
 *
 * 用于显示静态文本的组件
 *
 * Label（标签）组件用于在屏幕上显示文本信息
 * 与Button的区别是Label不处理触摸事件，是纯展示组件
 *
 * 支持的功能：
 * - 自定义显示文本
 * - 可配置的文字颜色
 * - 三种对齐方式：左对齐、居中、右对齐
 * - 基于Widget基类的组合模式
 *
 * 使用场景：
 * - 显示标题文字
 * - 显示信息提示
 * - 显示数值（如温度、电量等）
 */

#ifndef __UI_LABEL_H__
#define __UI_LABEL_H__

#include "widget.h"

/**
 * @brief 标签组件结构体
 *
 * 继承自Widget基类，添加文本显示相关属性
 */
typedef struct Label Label;

struct Label {
    Widget base;                  /**< Widget基类，必须放在结构体首位 */
    char text[64];                /**< 显示文本，最大63字符+结束符 */
    uint32_t text_color;          /**< 文字颜色，格式0x00RRGGBB */
    uint32_t align;               /**< 对齐方式：0左对齐，1居中，2右对齐 */
};

/**
 * @brief 标签左对齐常量
 *
 * 文字靠标签区域左边缘显示
 */
#define LABEL_ALIGN_LEFT   0

/**
 * @brief 标签居中对齐常量
 *
 * 文字在标签区域水平居中显示
 */
#define LABEL_ALIGN_CENTER 1

/**
 * @brief 标签右对齐常量
 *
 * 文字靠标签区域右边缘显示
 */
#define LABEL_ALIGN_RIGHT  2

/**
 * @brief 创建标签组件
 *
 * 初始化标签的所有属性
 * 默认文字颜色为白色（0x00FFFFFF），默认对齐方式为居中
 *
 * @param lbl 标签指针
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 标签宽度
 * @param height 标签高度
 * @param text 显示文本，传入NULL则显示空字符串
 */
void label_create(Label* lbl, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text);

/**
 * @brief 设置标签文本
 *
 * 修改标签显示的文字内容
 * 会自动标记需要重绘
 *
 * @param lbl 标签指针
 * @param text 新的文本
 */
void label_set_text(Label* lbl, const char* text);

/**
 * @brief 设置标签文字颜色
 *
 * @param lbl 标签指针
 * @param color 颜色值，格式0x00RRGGBB
 */
void label_set_color(Label* lbl, uint32_t color);

/**
 * @brief 设置标签对齐方式
 *
 * @param lbl 标签指针
 * @param align 对齐方式，使用LABEL_ALIGN_*宏
 */
void label_set_align(Label* lbl, uint32_t align);

/**
 * @brief 标签绘制函数
 *
 * 实现Widget的draw函数指针
 * 根据对齐方式计算文字位置并绘制
 *
 * @param w Widget指针（实际上是Label*）
 * @param ctx UI上下文指针
 */
void label_draw(Widget* w, UIContext* ctx);

#endif
