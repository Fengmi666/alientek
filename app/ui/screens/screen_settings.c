/**
 * @file screen_settings.c
 * @brief 设置界面实现
 */

#include <stdio.h>
#include "screen_settings.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

extern uint32_t screen_width;

static void screen_settings_on_enter(UIContext *ctx);
static void screen_settings_on_exit(UIContext *ctx);
static void screen_settings_draw_impl(UIContext *ctx);
static void screen_settings_touch_impl(UIContext *ctx, int x, int y, bool pressed);

const UIScreenOps screen_settings_ops = {
    .id = SCREEN_SETTINGS,
    .on_enter = screen_settings_on_enter,
    .on_exit = screen_settings_on_exit,
    .draw = screen_settings_draw_impl,
    .handle_touch = screen_settings_touch_impl,
};

static void screen_settings_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] SETTINGS enter\n");
}

static void screen_settings_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] SETTINGS exit\n");
}

static void screen_settings_draw_impl(UIContext *ctx)
{
    (void)ctx;
    lcd_clear(UI_COLOR_BG);
    ui_widgets_draw_status_bar();
    ui_widgets_draw_back_button();

    uint32_t center_x = screen_width / 2;
    uint32_t start_y = 80;

    lcd_draw_string_cn(center_x - 50, start_y, "SETTINGS", UI_COLOR_PRIMARY);
    lcd_draw_string_cn(center_x - 60, start_y + 50, "Display: 480x272", UI_COLOR_TEXT);
    lcd_draw_string_cn(center_x - 60, start_y + 80, "Touch: GT911", UI_COLOR_TEXT);
    lcd_draw_string_cn(center_x - 60, start_y + 110, "Brightness: 80%", UI_COLOR_TEXT);
    lcd_draw_string_cn(center_x - 60, start_y + 140, "Volume: 50%", UI_COLOR_TEXT);

    ui_widgets_draw_bottom_bar();
}

static void screen_settings_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

void screen_settings_draw(UIContext *ctx)
{
    screen_settings_draw_impl(ctx);
}

void screen_settings_handle_touch(UIContext *ctx, int x, int y)
{
    screen_settings_touch_impl(ctx, x, y, false);
}

const UIScreenOps* screen_settings_get_ops(void)
{
    return &screen_settings_ops;
}