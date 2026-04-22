/**
 * @file ui_widgets.h
 * @brief UI通用组件兼容层
 *
 * 提供与旧版ui_widgets API的兼容接口
 * 这些函数将调用新的Widget对象系统
 *
 * 背景说明：
 * 此模块是为了兼容旧的ui_widgets过程式API而设计的
 * 旧的API使用直接函数调用绘制UI元素
 * 新的系统采用Widget对象模型
 * 此兼容层桥接两种接口，方便逐步迁移
 *
 * 主要功能：
 * - 状态栏绘制（标题、时间、电量）
 * - 底部工具栏绘制
 * - 返回按钮绘制
 * - 温湿度显示
 * - 通用按钮绘制和触摸检测
 *
 * 使用场景：
 * - screen_*系列屏幕使用这些函数来绘制通用UI元素
 * - 新代码建议直接使用Widget对象系统
 */

#ifndef __UI_WIDGETS_H__
#define __UI_WIDGETS_H__

#include "../core/ui_types.h"
#include "../core/ui_config.h"

/**
 * @brief 初始化UI组件库
 *
 * 在使用ui_widgets系列函数前调用
 * 用于初始化内部状态
 *
 * 初始化内容：
 * - 重置时间显示的分钟记录
 */
void ui_widgets_init(void);

/**
 * @brief 绘制状态栏
 *
 * 绘制顶部状态栏，包含：
 * - 背景填充
 * - 左侧标题"CAR"
 * - 中间时间显示（HH:MM格式）
 * - 右侧电量百分比
 *
 * 时间每秒更新？不对，实际上只在分钟变化时更新
 * 时间显示逻辑由ui_widgets_draw_time_display()处理
 */
void ui_widgets_draw_status_bar(void);

/**
 * @brief 绘制底部工具栏
 *
 * 绘制底部固定工具栏区域
 * 包含三个功能按钮：CONFIG、REFRESH、ABOUT
 *
 * 按钮布局：
 * - 水平居中排列
 * - 间距均匀分布
 * - 每个按钮带背景和文字
 */
void ui_widgets_draw_bottom_bar(void);

/**
 * @brief 绘制返回按钮
 *
 * 在指定位置绘制返回按钮
 * 按钮显示文本"< BACK"
 *
 * 位置由ui_config.h中的宏定义：
 * - UI_BACK_BTN_X
 * - UI_BACK_BTN_Y
 * - UI_BACK_BTN_W
 * - UI_BACK_BTN_H
 */
void ui_widgets_draw_back_button(void);

/**
 * @brief 绘制时间显示
 *
 * 获取当前系统时间并显示
 * 格式为"HH:MM"的24小时制
 *
 * 优化逻辑：
 * 仅当分钟数发生变化时才重绘时间
 * 使用g_last_minute记录上次分钟值
 */
void ui_widgets_draw_time_display(void);

/**
 * @brief 绘制温湿度显示
 *
 * 在指定区域绘制温度和湿度数值
 *
 * 显示格式：
 * - TEMP: xx.x C
 * - HUM: xx.x %
 *
 * 位置：
 * - X坐标：屏幕中央
 * - Y坐标：UI_TEMP_HUMIDITY_Y
 * - 温度和湿度标签/数值分两行显示
 *
 * @param temp 温度值（摄氏度）
 * @param humidity 湿度值（百分比）
 */
void ui_widgets_draw_temp_humidity(float temp, float humidity);

/**
 * @brief 绘制通用按钮
 *
 * 绘制一个指定位置和大小的按钮
 *
 * 按钮特性：
 * - 带背景填充
 * - 居中显示文字
 * - 文字颜色可配置
 *
 * 按钮样式：
 * - 背景色为UI_COLOR_BUTTON
 * - 文字居中绘制
 *
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param w 按钮宽度
 * @param h 按钮高度
 * @param text 按钮显示文本
 * @param text_color 文字颜色
 */
void ui_widgets_draw_button(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                            const char *text, uint32_t text_color);

/**
 * @brief 检测坐标是否在按钮范围内
 *
 * 执行矩形碰撞检测
 * 判断给定的触摸坐标是否落在指定按钮区域内
 *
 * 主要用于触摸事件处理
 * 判断用户的触摸/点击是否命中某个按钮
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
                                uint32_t btn_w, uint32_t btn_h);

#endif
