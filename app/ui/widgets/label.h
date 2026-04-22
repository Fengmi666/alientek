/**
 * @file label.h
 * @brief 文本标签组件
 */

#ifndef __UI_LABEL_H__
#define __UI_LABEL_H__

#include "widget.h"

typedef struct Label Label;

struct Label {
    Widget base;
    char text[64];
    uint32_t text_color;
    uint32_t align;
};

#define LABEL_ALIGN_LEFT   0
#define LABEL_ALIGN_CENTER 1
#define LABEL_ALIGN_RIGHT  2

void label_create(Label* lbl, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* text);
void label_set_text(Label* lbl, const char* text);
void label_set_color(Label* lbl, uint32_t color);
void label_set_align(Label* lbl, uint32_t align);
void label_draw(Widget* w, UIContext* ctx);

#endif