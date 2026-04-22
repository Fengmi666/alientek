/**
 * @file widget.h
 * @brief Widget基类定义
 *
 * 定义所有UI组件的基类，包含坐标、尺寸、状态和回调函数
 *
 * Widget是整个UI组件系统的基础，采用组合模式设计
 * 具体组件（如Button、Label）通过嵌入Widget结构体来继承其属性和行为
 *
 * 设计模式说明：
 * - 使用函数指针实现多态，类似于C++的虚函数
 * - 每个具体组件需要实现draw、on_touch等函数指针
 * - 通过widget_*系列函数操作所有组件，保持接口统一
 *
 * 使用示例：
 * @code
 * // 创建按钮时，将Button结构体嵌入Widget
 * typedef struct {
 *     Widget base;           // 继承基类
 *     char text[32];         // 按钮特有属性
 *     // ...
 * } Button;
 *
 * // 初始化时调用widget_init
 * widget_init(&btn->base, WIDGET_TYPE_BUTTON, x, y, w, h);
 * btn->base.draw = button_draw;  // 设置绘制函数
 * @endcode
 */

#ifndef __WIDGET_H__
#define __WIDGET_H__

#include "../core/ui_types.h"

/**
 * @brief Widget基类初始化
 *
 * 初始化Widget结构体的所有通用属性
 * 所有具体组件在创建时必须首先调用此函数
 *
 * 初始化后的默认值：
 * - state = WIDGET_STATE_NORMAL
 * - visible = true
 * - needs_redraw = true
 * - draw/on_touch/contains = NULL
 * - user_data = NULL
 *
 * @param w 待初始化的Widget指针
 * @param type 组件类型，标识组件种类
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 组件宽度
 * @param height 组件高度
 */
void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t width, uint32_t height);

/**
 * @brief 检查坐标是否在组件范围内
 *
 * 执行矩形碰撞检测，判断给定的屏幕坐标是否落在组件区域内
 * 默认的contains实现，仅检测矩形范围
 *
 * 坐标系统：
 * - 使用屏幕绝对坐标
 * - 左上角为(0,0)，X向右增加，Y向下增加
 *
 * @param w Widget指针
 * @param x 待检测的X坐标
 * @param y 待检测的Y坐标
 * @return true表示坐标在组件范围内，false表示在范围外
 */
bool widget_contains(Widget* w, int x, int y);

/**
 * @brief 设置组件状态
 *
 * 改变组件的当前状态
 * 当状态发生变化时会自动标记组件需要重绘
 *
 * 状态流转：
 * - NORMAL -> PRESSED（用户按下）
 * - PRESSED -> NORMAL（用户释放）
 * - 任何状态 -> DISABLED（组件被禁用）
 *
 * @param w Widget指针
 * @param state 新的组件状态
 */
void widget_set_state(Widget* w, WidgetState state);

/**
 * @brief 设置组件可见性
 *
 * 控制组件是否显示在屏幕上
 * 改变可见性时会标记组件需要重绘
 *
 * @param w Widget指针
 * @param visible true显示组件，false隐藏组件
 */
void widget_set_visible(Widget* w, bool visible);

/**
 * @brief 设置用户数据指针
 *
 * 将任意类型的数据关联到组件
 * 常用于存储组件的附加信息或上下文
 *
 * @param w Widget指针
 * @param data 用户自定义数据指针
 */
void widget_set_user_data(Widget* w, void* data);

/**
 * @brief 获取用户数据指针
 *
 * @param w Widget指针
 * @return 之前通过widget_set_user_data设置的数据指针
 */
void* widget_get_user_data(Widget* w);

/**
 * @brief 绘制组件
 *
 * 执行组件的绘制逻辑
 * 仅在组件可见且needs_redraw为true时才执行实际绘制
 * 绘制完成后自动清除needs_redraw标记
 *
 * 绘制流程：
 * 1. 检查visible和needs_redraw标志
 * 2. 调用组件的draw函数指针
 * 3. 清除needs_redraw标记
 *
 * @param w Widget指针
 * @param ctx UI上下文指针，提供屏幕信息
 */
void widget_draw(Widget* w, UIContext* ctx);

/**
 * @brief 处理触摸事件
 *
 * 负责将触摸事件分发给组件
 * 首先检测触摸点是否在组件范围内
 * 如果在，则调用组件的on_touch回调函数
 *
 * 触摸流程：
 * 1. 检查组件是否可见
 * 2. 调用widget_contains检测坐标
 * 3. 如果命中，调用on_touch回调
 *
 * @param w Widget指针
 * @param ctx UI上下文指针
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @param pressed true表示按下事件，false表示释放事件
 */
void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);

/**
 * @brief 标记组件需要重绘
 *
 * 设置needs_redraw为true
 * 下次UI主循环检测到时会重新绘制此组件
 * 通常在组件数据或状态发生变化时调用
 *
 * @param w Widget指针
 */
void widget_mark_needs_redraw(Widget* w);

/**
 * @brief 清除重绘标记
 *
 * 设置needs_redraw为false
 * 表示组件已经绘制完成，与屏幕内容同步
 *
 * @param w Widget指针
 */
void widget_clear_needs_redraw(Widget* w);

/**
 * @brief 查询组件是否需要重绘
 *
 * @param w Widget指针
 * @return true表示组件需要重绘，false表示已同步
 */
bool widget_needs_redraw(Widget* w);

#endif
