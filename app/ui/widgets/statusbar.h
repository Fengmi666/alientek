/**
 * @file statusbar.h
 * @brief 状态栏组件
 *
 * 复合组件：包含时间显示、温度湿度显示
 */

#ifndef __UI_STATUSBAR_H__
#define __UI_STATUSBAR_H__

#include "widget.h"
#include "label.h"

typedef struct StatusBar StatusBar;

typedef struct {
    float temperature;
    float humidity;
    int battery_level;
} StatusBarData;

struct StatusBar {
    Widget base;
    Label title;
    Label time_label;
    Label battery_label;
    StatusBarData data;
    int last_minute;
};

void statusbar_create(StatusBar* sb, uint32_t x, uint32_t y, uint32_t width);
void statusbar_set_data(StatusBar* sb, float temp, float humidity, int battery);
void statusbar_update_time(StatusBar* sb);
void statusbar_draw(Widget* w, UIContext* ctx);

#endif