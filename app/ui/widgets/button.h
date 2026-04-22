/**
 * @file button.h
 * @brief 按钮组件
 *
 * 带触摸判定与回调的按钮组件
 */

#ifndef __UI_BUTTON_H__
#define __UI_BUTTON_H__

#include "widget.h"

typedef struct Button Button;
typedef void (*ButtonCallback)(Button* btn, UIContext* ctx);

struct Button {
    Widget base;
    char text[32];
    uint32_t text_color;
    uint32_t bg_color;
    uint32_t pressed_bg_color;
    ButtonCallback callback;
};

void button_create(Button* btn, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text);
void button_set_text(Button* btn, const char* text);
void button_set_colors(Button* btn, uint32_t normal_bg, uint32_t pressed_bg, uint32_t text_col);
void button_set_callback(Button* btn, ButtonCallback callback);
void button_draw(Widget* w, UIContext* ctx);
void button_on_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);

#endif