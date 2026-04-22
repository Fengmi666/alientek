/**
 * @file ui_widgets.c
 * @brief UI通用组件实现
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../../bsp/lcd/lcd.h"
#include "ui_widgets.h"
#include "ui_config.h"

extern uint32_t screen_width;
extern uint32_t screen_height;

static int g_last_minute = -1;

void ui_widgets_init(void)
{
    g_last_minute = -1;
}

void ui_widgets_draw_time_display(void)
{
    time_t now;
    struct tm *tm_info;
    char time_str[32] = {0};

    time(&now);
    tm_info = localtime(&now);

    if (g_last_minute != tm_info->tm_min) {
        g_last_minute = tm_info->tm_min;
        snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);
        uint32_t x = screen_width / 2 - strlen(time_str) * 4;
        lcd_draw_string_cn(x, 8, time_str, UI_COLOR_TEXT);
    }
}

void ui_widgets_draw_status_bar(void)
{
    lcd_fill(0, UI_STATUS_BAR_Y, screen_width - 1, UI_STATUS_BAR_HEIGHT, UI_COLOR_STATUS_BAR);
    lcd_draw_string_cn(5, 8, "CAR", UI_COLOR_PRIMARY);
    ui_widgets_draw_time_display();
    lcd_draw_string_cn(screen_width - 35, 8, "85%", UI_COLOR_TEXT);
}

void ui_widgets_draw_bottom_bar(void)
{
    uint32_t btn_y = screen_height - UI_BOTTOM_BAR_Y_OFFSET;
    uint32_t total_width = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2;
    uint32_t start_x = (screen_width - total_width) / 2;

    lcd_fill(0, btn_y - 5, screen_width - 1, btn_y + UI_BTN_HEIGHT + 5, UI_COLOR_BOTTOM_BAR);

    lcd_fill(start_x, btn_y, start_x + UI_BTN_WIDTH, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + 15, btn_y + 10, "CONFIG", UI_COLOR_TEXT);

    lcd_fill(start_x + UI_BTN_WIDTH + UI_BTN_SPACING, btn_y,
             start_x + UI_BTN_WIDTH * 2 + UI_BTN_SPACING, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + UI_BTN_WIDTH + UI_BTN_SPACING + 18, btn_y + 10, "REFRESH", UI_COLOR_PRIMARY);

    lcd_fill(start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2, btn_y,
             start_x + UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2, btn_y + UI_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2 + 18, btn_y + 10, "ABOUT", UI_COLOR_TEXT);
}

void ui_widgets_draw_back_button(void)
{
    lcd_fill(UI_BACK_BTN_X, UI_BACK_BTN_Y, UI_BACK_BTN_X + UI_BACK_BTN_W, UI_BACK_BTN_Y + UI_BACK_BTN_H, UI_COLOR_BUTTON);
    lcd_draw_string_cn(UI_BACK_BTN_X + 12, UI_BACK_BTN_Y + 8, "< BACK", UI_COLOR_TEXT);
}

void ui_widgets_draw_temp_humidity(float temp, float humidity)
{
    char temp_str[32];
    char hum_str[32];

    snprintf(temp_str, sizeof(temp_str), "%.1f C", temp);
    snprintf(hum_str, sizeof(hum_str), "%.1f %%", humidity);

    uint32_t center_x = screen_width / 2;
    uint32_t y = UI_TEMP_HUMIDITY_Y;

    lcd_draw_string_cn(center_x - 50, y, "TEMP:", UI_COLOR_TEXT_DIM);
    lcd_draw_string_cn(center_x + 20, y, temp_str, UI_COLOR_PRIMARY);
    lcd_draw_string_cn(center_x - 50, y + 18, "HUM:", UI_COLOR_TEXT_DIM);
    lcd_draw_string_cn(center_x + 20, y + 18, hum_str, UI_COLOR_PRIMARY);
}

void ui_widgets_draw_button(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                           const char *text, uint32_t text_color)
{
    lcd_fill(x, y, x + w, y + h, UI_COLOR_BUTTON);
    uint32_t text_x = x + (w - strlen(text) * 8) / 2;
    uint32_t text_y = y + (h - 16) / 2;
    lcd_draw_string_cn(text_x, text_y, text, text_color);
}

bool ui_widgets_touch_in_button(int x, int y, uint32_t btn_x, uint32_t btn_y,
                               uint32_t btn_w, uint32_t btn_h)
{
    return (x >= btn_x && x <= btn_x + btn_w && y >= btn_y && y <= btn_y + btn_h);
}