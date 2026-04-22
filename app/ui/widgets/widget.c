/**
 * @file widget.c
 * @brief Widget基类实现
 */

#include <string.h>
#include "widget.h"

void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    memset(w, 0, sizeof(Widget));
    w->type = type;
    w->x = x;
    w->y = y;
    w->width = width;
    w->height = height;
    w->state = WIDGET_STATE_NORMAL;
    w->visible = true;
    w->needs_redraw = true;
}

bool widget_contains(Widget* w, int x, int y)
{
    return (x >= (int)w->x && x <= (int)(w->x + w->width) &&
            y >= (int)w->y && y <= (int)(w->y + w->height));
}

void widget_set_state(Widget* w, WidgetState state)
{
    if (w->state != state) {
        w->state = state;
        w->needs_redraw = true;
    }
}

void widget_set_visible(Widget* w, bool visible)
{
    if (w->visible != visible) {
        w->visible = visible;
        w->needs_redraw = true;
    }
}

void widget_set_user_data(Widget* w, void* data)
{
    w->user_data = data;
}

void* widget_get_user_data(Widget* w)
{
    return w->user_data;
}

void widget_draw(Widget* w, UIContext* ctx)
{
    if (!w->visible || !w->needs_redraw) {
        return;
    }
    if (w->draw) {
        w->draw(w, ctx);
    }
    w->needs_redraw = false;
}

void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed)
{
    if (!w->visible) {
        return;
    }
    if (widget_contains(w, x, y)) {
        if (w->on_touch) {
            w->on_touch(w, ctx, x, y, pressed);
        }
    }
}

void widget_mark_needs_redraw(Widget* w)
{
    w->needs_redraw = true;
}

void widget_clear_needs_redraw(Widget* w)
{
    w->needs_redraw = false;
}

bool widget_needs_redraw(Widget* w)
{
    return w->needs_redraw;
}