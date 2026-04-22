/**
 * @file ui_manager.c
 * @brief UI管理器核心实现
 *
 * 负责UI系统的初始化、事件处理、屏幕绘制和导航管理
 * 采用屏幕对象查表模式，遵循开闭原则
 */

#include <stdio.h>
#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "ui_manager.h"
#include "ui_types.h"
#include "ui_widgets.h"
#include "ui_config.h"
#include "screens/screen_home.h"
#include "screens/screen_settings.h"
#include "screens/screen_nav.h"
#include "screens/screen_music.h"
#include "screens/screen_rearview.h"

static UIContext g_ui_ctx = {0};

uint32_t screen_width = 480;
uint32_t screen_height = 272;

typedef struct {
    int pressed;
    int press_x;
    int press_y;
    int last_screen;
} TouchState;

static TouchState g_touch_state = {0};

static const UIScreenOps* g_screens[SCREEN_COUNT] = {0};

int ui_manager_init(void)
{
    memset(&g_ui_ctx, 0, sizeof(g_ui_ctx));
    g_ui_ctx.current_screen = SCREEN_HOME;
    g_ui_ctx.needs_redraw = true;
    g_ui_ctx.stack_top = -1;

    g_screens[SCREEN_HOME] = screen_home_get_ops();
    g_screens[SCREEN_SETTINGS] = screen_settings_get_ops();
    g_screens[SCREEN_NAVIGATION] = screen_nav_get_ops();
    g_screens[SCREEN_MUSIC] = screen_music_get_ops();
    g_screens[SCREEN_REARVIEW] = screen_rearview_get_ops();

    LCD_Params params = lcd_get_params();
    screen_width = params.width;
    screen_height = params.height;

    ui_widgets_init();
    return 0;
}

void ui_manager_deinit(void)
{
    g_ui_ctx.needs_redraw = true;
}

void ui_manager_handle_touch(int x, int y, bool pressed)
{
    if (pressed) {
        g_touch_state.pressed = 1;
        g_touch_state.press_x = x;
        g_touch_state.press_y = y;
    } else {
        if (!g_touch_state.pressed) {
            return;
        }

        int release_x = g_touch_state.press_x;
        int release_y = g_touch_state.press_y;
        g_touch_state.pressed = 0;

        if (g_ui_ctx.current_screen != SCREEN_HOME) {
            if (ui_widgets_touch_in_button(release_x, release_y,
                UI_BACK_BTN_X, UI_BACK_BTN_Y, UI_BACK_BTN_W, UI_BACK_BTN_H)) {
                ui_manager_go_back();
                return;
            }
        }

        uint32_t btn_y = screen_height - UI_BOTTOM_BAR_Y_OFFSET;
        uint32_t total_width = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2;
        uint32_t start_x = (screen_width - total_width) / 2;

        if (ui_widgets_touch_in_button(release_x, release_y, start_x, btn_y, UI_BTN_WIDTH, UI_BTN_HEIGHT)) {
            while (g_ui_ctx.stack_top >= 0) {
                ui_manager_go_back();
            }
            g_ui_ctx.needs_redraw = true;
            return;
        }
        else if (ui_widgets_touch_in_button(release_x, release_y,
                   start_x + UI_BTN_WIDTH + UI_BTN_SPACING, btn_y, UI_BTN_WIDTH, UI_BTN_HEIGHT)) {
            printf("[Touch] REFRESH\n");
            g_ui_ctx.needs_redraw = true;
            return;
        }
        else if (ui_widgets_touch_in_button(release_x, release_y,
                   start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2, btn_y, UI_BTN_WIDTH, UI_BTN_HEIGHT)) {
            printf("[Touch] ABOUT\n");
            return;
        }

        const UIScreenOps* ops = g_screens[g_ui_ctx.current_screen];
        if (ops && ops->handle_touch) {
            ops->handle_touch(&g_ui_ctx, release_x, release_y, pressed);
        }
    }
}

bool ui_manager_needs_redraw(void)
{
    return g_ui_ctx.needs_redraw || (g_ui_ctx.animation_frame % UI_ANIMATION_FPS == 0);
}

void ui_manager_redraw(void)
{
    const UIScreenOps* ops = g_screens[g_ui_ctx.current_screen];
    if (ops && ops->draw) {
        ops->draw(&g_ui_ctx);
    }

    lcd_sync();
    g_ui_ctx.animation_frame++;
    g_ui_ctx.needs_redraw = false;
}

void ui_manager_set_redraw(bool value)
{
    g_ui_ctx.needs_redraw = value;
}

void ui_manager_navigate_to(UIScreen screen)
{
    if (screen >= SCREEN_COUNT || screen < 0) {
        return;
    }

    if (screen == g_ui_ctx.current_screen) {
        return;
    }

    const UIScreenOps* current_ops = g_screens[g_ui_ctx.current_screen];
    if (current_ops && current_ops->on_exit) {
        current_ops->on_exit(&g_ui_ctx);
    }

    if (g_ui_ctx.stack_top < UI_SCREEN_STACK_SIZE - 1) {
        g_ui_ctx.stack_top++;
        g_ui_ctx.screen_stack[g_ui_ctx.stack_top] = g_ui_ctx.current_screen;
    }

    g_ui_ctx.current_screen = screen;
    g_ui_ctx.needs_redraw = true;

    const UIScreenOps* new_ops = g_screens[screen];
    if (new_ops && new_ops->on_enter) {
        new_ops->on_enter(&g_ui_ctx);
    }
}

void ui_manager_go_back(void)
{
    if (g_ui_ctx.stack_top < 0) {
        if (g_ui_ctx.current_screen != SCREEN_HOME) {
            ui_manager_navigate_to(SCREEN_HOME);
        }
        return;
    }

    const UIScreenOps* current_ops = g_screens[g_ui_ctx.current_screen];
    if (current_ops && current_ops->on_exit) {
        current_ops->on_exit(&g_ui_ctx);
    }

    g_ui_ctx.current_screen = g_ui_ctx.screen_stack[g_ui_ctx.stack_top];
    g_ui_ctx.stack_top--;
    g_ui_ctx.needs_redraw = true;

    const UIScreenOps* new_ops = g_screens[g_ui_ctx.current_screen];
    if (new_ops && new_ops->on_enter) {
        new_ops->on_enter(&g_ui_ctx);
    }
}

UIScreen ui_manager_get_current_screen(void)
{
    return g_ui_ctx.current_screen;
}

void ui_button_about(void)
{
    printf("=================================\n");
    printf("  Car Terminal v1.0\n");
    printf("  Target: T527 IMX6ULL\n");
    printf("  LCD: 480x272\n");
    printf("  Touch: GT911\n");
    printf("=================================\n");
}