/**
 * @file label.c
 * @brief 文本标签组件实现
 */

#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "label.h"

void label_create(Label* lbl, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text)
{
    widget_init(&lbl->base, WIDGET_TYPE_LABEL, x, y, width, height);
    if (text) {
        strncpy(lbl->text, text, sizeof(lbl->text) - 1);
    } else {
        lbl->text[0] = '\0';
    }
    lbl->text_color = 0x00FFFFFF;
    lbl->align = LABEL_ALIGN_CENTER;

    lbl->base.draw = label_draw;
    lbl->base.on_touch = NULL;
    lbl->base.contains = NULL;
}

void label_set_text(Label* lbl, const char* text)
{
    if (text) {
        strncpy(lbl->text, text, sizeof(lbl->text) - 1);
    } else {
        lbl->text[0] = '\0';
    }
    widget_mark_needs_redraw(&lbl->base);
}

void label_set_color(Label* lbl, uint32_t color)
{
    lbl->text_color = color;
    widget_mark_needs_redraw(&lbl->base);
}

void label_set_align(Label* lbl, uint32_t align)
{
    lbl->align = align;
    widget_mark_needs_redraw(&lbl->base);
}

void label_draw(Widget* w, UIContext* ctx)
{
    (void)ctx;
    Label* lbl = (Label*)w;

    uint32_t text_len = 0;
    while (lbl->text[text_len] && text_len < sizeof(lbl->text)) {
        text_len++;
    }

    uint32_t text_x;
    if (lbl->align == LABEL_ALIGN_LEFT) {
        text_x = w->x;
    } else if (lbl->align == LABEL_ALIGN_RIGHT) {
        text_x = w->x + w->width - text_len * 8;
    } else {
        text_x = w->x + (w->width - text_len * 8) / 2;
    }

    uint32_t text_y = w->y + (w->height - 16) / 2;
    lcd_draw_string_cn(text_x, text_y, lbl->text, lbl->text_color);
}