/**
 * @file statusbar.c
 * @brief 状态栏组件实现
 */

#include <string.h>
#include <time.h>
#include "../../bsp/lcd/lcd.h"
#include "../core/ui_config.h"
#include "statusbar.h"

void statusbar_create(StatusBar* sb, uint32_t x, uint32_t y, uint32_t width)
{
    widget_init(&sb->base, WIDGET_TYPE_STATUSBAR, x, y, width, UI_STATUS_BAR_HEIGHT);

    label_create(&sb->title, x + 5, 8, 30, 16, "CAR");
    sb->title.text_color = UI_COLOR_PRIMARY;

    label_create(&sb->time_label, width / 2 - 20, 8, 50, 16, "00:00");
    sb->time_label.text_color = UI_COLOR_TEXT;
    sb->time_label.align = LABEL_ALIGN_CENTER;

    char batt_str[16];
    snprintf(batt_str, sizeof(batt_str), "%d%%", 85);
    label_create(&sb->battery_label, width - 40, 8, 35, 16, batt_str);
    sb->battery_label.text_color = UI_COLOR_TEXT;

    sb->data.temperature = 25.0f;
    sb->data.humidity = 60.0f;
    sb->data.battery_level = 85;
    sb->last_minute = -1;

    sb->base.draw = statusbar_draw;
    sb->base.on_touch = NULL;
    sb->base.contains = NULL;
}

void statusbar_set_data(StatusBar* sb, float temp, float humidity, int battery)
{
    sb->data.temperature = temp;
    sb->data.humidity = humidity;
    sb->data.battery_level = battery;
    widget_mark_needs_redraw(&sb->base);
}

void statusbar_update_time(StatusBar* sb)
{
    time_t now;
    struct tm* tm_info;
    char time_str[16] = {0};

    time(&now);
    tm_info = localtime(&now);

    if (sb->last_minute != tm_info->tm_min) {
        sb->last_minute = tm_info->tm_min;
        snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);
        label_set_text(&sb->time_label, time_str);
    }
}

void statusbar_draw(Widget* w, UIContext* ctx)
{
    (void)ctx;
    StatusBar* sb = (StatusBar*)w;

    uint32_t bar_height = UI_STATUS_BAR_HEIGHT;
    uint32_t bar_y = w->y;

    lcd_fill(w->x, bar_y, w->x + w->width, bar_y + bar_height, UI_COLOR_STATUS_BAR);

    label_draw(&sb->title.base, ctx);

    statusbar_update_time(sb);
    label_draw(&sb->time_label.base, ctx);

    char batt_str[16];
    snprintf(batt_str, sizeof(batt_str), "%d%%", sb->data.battery_level);
    label_set_text(&sb->battery_label, batt_str);
    label_draw(&sb->battery_label.base, ctx);
}