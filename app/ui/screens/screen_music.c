/**
 * @file screen_music.c
 * @brief 音乐播放界面实现
 */

#include <stdio.h>
#include "screen_music.h"
#include "../core/ui_manager.h"
#include "../widgets/ui_widgets.h"
#include "../core/ui_config.h"
#include "../../bsp/lcd/lcd.h"

extern uint32_t screen_width;
extern uint32_t screen_height;

static void screen_music_on_enter(UIContext *ctx);
static void screen_music_on_exit(UIContext *ctx);
static void screen_music_draw_impl(UIContext *ctx);
static void screen_music_touch_impl(UIContext *ctx, int x, int y, bool pressed);

const UIScreenOps screen_music_ops = {
    .id = SCREEN_MUSIC,
    .on_enter = screen_music_on_enter,
    .on_exit = screen_music_on_exit,
    .draw = screen_music_draw_impl,
    .handle_touch = screen_music_touch_impl,
};

static void screen_music_on_enter(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] MUSIC enter\n");
}

static void screen_music_on_exit(UIContext *ctx)
{
    (void)ctx;
    printf("[Screen] MUSIC exit\n");
}

static void screen_music_draw_impl(UIContext *ctx)
{
    (void)ctx;
    lcd_clear(UI_COLOR_BG);
    ui_widgets_draw_status_bar();
    ui_widgets_draw_back_button();

    uint32_t center_x = screen_width / 2;
    uint32_t center_y = screen_height / 2;
    uint32_t btn_y = center_y + 40;

    lcd_draw_string_cn(center_x - 40, center_y - 30, "Music Player", UI_COLOR_PRIMARY);
    lcd_draw_string_cn(center_x - 50, center_y, "No Track Playing", UI_COLOR_TEXT_DIM);

    lcd_fill(center_x - 100, btn_y, center_x - 20, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x - 85, btn_y + 10, "PREV", UI_COLOR_TEXT);

    lcd_fill(center_x - 15, btn_y, center_x + 15, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x - 5, btn_y + 10, "||", UI_COLOR_TEXT);

    lcd_fill(center_x + 20, btn_y, center_x + 100, btn_y + 35, UI_COLOR_BUTTON);
    lcd_draw_string_cn(center_x + 35, btn_y + 10, "NEXT", UI_COLOR_TEXT);

    ui_widgets_draw_bottom_bar();
}

static void screen_music_touch_impl(UIContext *ctx, int x, int y, bool pressed)
{
    (void)ctx;
    (void)x;
    (void)y;
    (void)pressed;
}

void screen_music_draw(UIContext *ctx)
{
    screen_music_draw_impl(ctx);
}

void screen_music_handle_touch(UIContext *ctx, int x, int y)
{
    screen_music_touch_impl(ctx, x, y, false);
}

const UIScreenOps* screen_music_get_ops(void)
{
    return &screen_music_ops;
}