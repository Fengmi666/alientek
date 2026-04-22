/**
 * @file screen_home.c
 * @brief 首页（主屏幕）实现
 */

#include <stdio.h>
#include "screen_home.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

extern uint32_t screen_width;
extern uint32_t screen_height;

static void screen_home_on_enter(UIContext *ctx);
static void screen_home_on_exit(UIContext *ctx);
static void screen_home_draw_impl(UIContext *ctx);
static void screen_home_touch_impl(UIContext *ctx, int x, int y, bool pressed);

const UIScreenOps screen_home_ops = {
    .id = SCREEN_HOME,
    .on_enter = screen_home_on_enter,
    .on_exit = screen_home_on_exit,
    .draw = screen_home_draw_impl,
    .handle_touch = screen_home_touch_impl,
};

static void screen_home_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] HOME enter\n");
}

static void screen_home_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] HOME exit\n");
}

static void screen_home_draw_impl(UIContext *ctx)
{
    (void)ctx;
    lcd_clear(UI_COLOR_BG);
    ui_widgets_draw_status_bar();
    ui_widgets_draw_temp_humidity(25.5, 60.0);

    uint32_t btn_area_y = UI_HOME_BTN_AREA_Y;
    uint32_t total_width = UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3;
    uint32_t start_x = (screen_width - total_width) / 2;

    lcd_fill(start_x, btn_area_y, start_x + UI_HOME_BTN_WIDTH, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + 20, btn_area_y + 25, "NAV", UI_COLOR_TEXT);
    lcd_draw_string_cn(start_x + 15, btn_area_y + 45, "导航", UI_COLOR_TEXT_DIM);

    lcd_fill(start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING, btn_area_y,
             start_x + UI_HOME_BTN_WIDTH * 2 + UI_HOME_BTN_SPACING, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING + 20, btn_area_y + 25, "MUSIC", UI_COLOR_TEXT);
    lcd_draw_string_cn(start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING + 23, btn_area_y + 45, "音乐", UI_COLOR_TEXT_DIM);

    lcd_fill(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2, btn_area_y,
             start_x + UI_HOME_BTN_WIDTH * 3 + UI_HOME_BTN_SPACING * 2, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2 + 15, btn_area_y + 25, "REAR", UI_COLOR_TEXT);
    lcd_draw_string_cn(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2 + 23, btn_area_y + 45, "后视", UI_COLOR_TEXT_DIM);

    lcd_fill(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3, btn_area_y,
             start_x + UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3, btn_area_y + UI_HOME_BTN_HEIGHT, UI_COLOR_BUTTON);
    lcd_draw_string_cn(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3 + 20, btn_area_y + 25, "CONFIG", UI_COLOR_TEXT);
    lcd_draw_string_cn(start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3 + 23, btn_area_y + 45, "设置", UI_COLOR_TEXT_DIM);

    ui_widgets_draw_bottom_bar();
}

static void screen_home_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    (void)pressed;
    uint32_t btn_area_y = UI_HOME_BTN_AREA_Y;
    uint32_t total_width = UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3;
    uint32_t start_x = (screen_width - total_width) / 2;

    if (y >= btn_area_y && y <= btn_area_y + UI_HOME_BTN_HEIGHT) {
        if (x >= start_x && x <= start_x + UI_HOME_BTN_WIDTH) {
            ui_manager_navigate_to(SCREEN_NAVIGATION);
        }
        else if (x >= start_x + UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 2 + UI_HOME_BTN_SPACING) {
            ui_manager_navigate_to(SCREEN_MUSIC);
        }
        else if (x >= start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 2 &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 3 + UI_HOME_BTN_SPACING * 2) {
            ui_manager_navigate_to(SCREEN_REARVIEW);
        }
        else if (x >= start_x + (UI_HOME_BTN_WIDTH + UI_HOME_BTN_SPACING) * 3 &&
                 x <= start_x + UI_HOME_BTN_WIDTH * 4 + UI_HOME_BTN_SPACING * 3) {
            ui_manager_navigate_to(SCREEN_SETTINGS);
        }
    }
}

void screen_home_draw(UIContext *ctx)
{
    screen_home_draw_impl(ctx);
}

void screen_home_handle_touch(UIContext *ctx, int x, int y)
{
    screen_home_touch_impl(ctx, x, y, false);
}

const UIScreenOps* screen_home_get_ops(void)
{
    return &screen_home_ops;
}