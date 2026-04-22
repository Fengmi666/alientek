/**
 * @file widget.h
 * @brief Widget基类定义
 *
 * 定义所有UI组件的基类，包含坐标、尺寸、状态和回调函数
 */

#ifndef __WIDGET_H__
#define __WIDGET_H__

#include "../core/ui_types.h"

void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
bool widget_contains(Widget* w, int x, int y);
void widget_set_state(Widget* w, WidgetState state);
void widget_set_visible(Widget* w, bool visible);
void widget_set_user_data(Widget* w, void* data);
void* widget_get_user_data(Widget* w);
void widget_draw(Widget* w, UIContext* ctx);
void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);
void widget_mark_needs_redraw(Widget* w);
void widget_clear_needs_redraw(Widget* w);
bool widget_needs_redraw(Widget* w);

#endif