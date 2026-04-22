/**
 * @file screen_rearview.c
 * @brief 后视摄像头界面实现
 */

#include <stdio.h>
#include "screen_rearview.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

extern uint32_t screen_width;
extern uint32_t screen_height;

static void screen_rearview_on_enter(UIContext *ctx);
static void screen_rearview_on_exit(UIContext *ctx);
static void screen_rearview_draw_impl(UIContext *ctx);
static void screen_rearview_touch_impl(UIContext *ctx, int x, int y, bool pressed);

const UIScreenOps screen_rearview_ops = {
    .id = SCREEN_REARVIEW,
    .on_enter = screen_rearview_on_enter,
    .on_exit = screen_rearview_on_exit,
    .draw = screen_rearview_draw_impl,
    .handle_touch = screen_rearview_touch_impl,
};

static void screen_rearview_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] REARVIEW enter\n");
}

static void screen_rearview_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] REARVIEW exit\n");
}

static void screen_rearview_draw_impl(UIContext *ctx)
{
    (void)ctx;
    lcd_clear(UI_COLOR_BG);
    ui_widgets_draw_status_bar();
    ui_widgets_draw_back_button();

    uint32_t center_x = screen_width / 2;
    uint32_t center_y = screen_height / 2;

    lcd_draw_string_cn(center_x - 50, center_y - 20, "Rear Camera", UI_COLOR_PRIMARY);
    lcd_draw_string_cn(center_x - 60, center_y + 10, "Video Input Active", UI_COLOR_TEXT_DIM);

    ui_widgets_draw_bottom_bar();
}

static void screen_rearview_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

void screen_rearview_draw(UIContext *ctx)
{
    screen_rearview_draw_impl(ctx);
}

void screen_rearview_handle_touch(UIContext *ctx, int x, int y)
{
    screen_rearview_touch_impl(ctx, x, y, false);
}

const UIScreenOps* screen_rearview_get_ops(void)
{
    return &screen_rearview_ops;
}