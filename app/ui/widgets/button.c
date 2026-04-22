/**
 * @file button.c
 * @brief 按钮组件实现
 */

#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "../core/ui_config.h"
#include "button.h"

void button_create(Button* btn, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text)
{
    widget_init(&btn->base, WIDGET_TYPE_BUTTON, x, y, width, height);
    strncpy(btn->text, text, sizeof(btn->text) - 1);
    btn->text_color = UI_COLOR_TEXT;
    btn->bg_color = UI_COLOR_BUTTON;
    btn->pressed_bg_color = 0x00556677;
    btn->callback = NULL;

    btn->base.draw = button_draw;
    btn->base.on_touch = button_on_touch;
    btn->base.contains = NULL;
}

void button_set_text(Button* btn, const char* text)
{
    strncpy(btn->text, text, sizeof(btn->text) - 1);
    widget_mark_needs_redraw(&btn->base);
}

void button_set_colors(Button* btn, uint32_t normal_bg, uint32_t pressed_bg, uint32_t text_col)
{
    btn->bg_color = normal_bg;
    btn->pressed_bg_color = pressed_bg;
    btn->text_color = text_col;
    widget_mark_needs_redraw(&btn->base);
}

void button_set_callback(Button* btn, ButtonCallback callback)
{
    btn->callback = callback;
}

void button_draw(Widget* w, UIContext* ctx)
{
    (void)ctx;
    Button* btn = (Button*)w;
    uint32_t bg_color = (w->state == WIDGET_STATE_PRESSED) ? btn->pressed_bg_color : btn->bg_color;

    lcd_fill(w->x, w->y, w->x + w->width, w->y + w->height, bg_color);

    uint32_t text_len = 0;
    while (btn->text[text_len] && text_len < sizeof(btn->text)) {
        text_len++;
    }
    uint32_t text_x = w->x + (w->width - text_len * 8) / 2;
    uint32_t text_y = w->y + (w->height - 16) / 2;
    lcd_draw_string_cn(text_x, text_y, btn->text, btn->text_color);
}

void button_on_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed)
{
    (void)x;
    (void)y;
    Button* btn = (Button*)w;

    if (pressed) {
        widget_set_state(w, WIDGET_STATE_PRESSED);
    } else {
        if (w->state == WIDGET_STATE_PRESSED && btn->callback) {
            btn->callback(btn, ctx);
        }
        widget_set_state(w, WIDGET_STATE_NORMAL);
    }
}