/**
 * @file ui_manager.c
 * @brief UI管理器核心实现
 *
 * 负责UI系统的初始化、事件处理、屏幕绘制和导航管理
 * 采用页面自动注册机制，遵循开闭原则
 */

#include <stdio.h>
#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "ui_manager.h"
#include "ui_types.h"
#include "ui_config.h"
#include "../widgets/widget.h"
#include "../widgets/button.h"

#define MAX_REGISTERED_SCREENS 16

typedef struct {
    int pressed;
    int press_x;
    int press_y;
    int last_screen;
} TouchState;

static UIContext g_ui_ctx = {0};
uint32_t screen_width = 480;
uint32_t screen_height = 272;
static TouchState g_touch_state = {0};
static const UIScreenOps* g_screens[SCREEN_COUNT] = {0};
static const UIScreenOps* g_registered_screens[MAX_REGISTERED_SCREENS] = {0};
static uint32_t g_registered_count = 0;

void ui_manager_register_screen(const UIScreenOps* ops)
{
    if (!ops || g_registered_count >= MAX_REGISTERED_SCREENS) {
        return;
    }
    if (ops->id >= SCREEN_COUNT) {
        return;
    }
    g_screens[ops->id] = ops;
    g_registered_screens[g_registered_count++] = ops;
    printf("[UI] Registered screen: %d\n", ops->id);
    fflush(stdout);
}

#define REGISTER_SCREEN(_screen_getter) \
    do { \
        extern const UIScreenOps* _screen_getter(void); \
        ui_manager_register_screen(_screen_getter()); \
    } while(0)

int ui_manager_init(void)
{
    memset(&g_ui_ctx, 0, sizeof(g_ui_ctx));

    LCD_Params params = lcd_get_params();
    g_ui_ctx.screen_width = params.width;
    g_ui_ctx.screen_height = params.height;
    screen_width = params.width;
    screen_height = params.height;

    g_ui_ctx.current_screen = SCREEN_HOME;
    g_ui_ctx.needs_redraw = true;
    g_ui_ctx.stack_top = -1;

    REGISTER_SCREEN(screen_home_get_ops);
    REGISTER_SCREEN(screen_settings_get_ops);
    REGISTER_SCREEN(screen_nav_get_ops);
    REGISTER_SCREEN(screen_music_get_ops);
    REGISTER_SCREEN(screen_rearview_get_ops);

    printf("[UI] Manager initialized (screen: %dx%d)\n",
           g_ui_ctx.screen_width, g_ui_ctx.screen_height);
    fflush(stdout);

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
            uint32_t back_btn_x = UI_BACK_BTN_X;
            uint32_t back_btn_y = UI_BACK_BTN_Y;
            uint32_t back_btn_w = UI_BACK_BTN_W;
            uint32_t back_btn_h = UI_BACK_BTN_H;

            if (release_x >= back_btn_x && release_x <= back_btn_x + back_btn_w &&
                release_y >= back_btn_y && release_y <= back_btn_y + back_btn_h) {
                ui_manager_go_back();
                return;
            }
        }

        uint32_t btn_y = g_ui_ctx.screen_height - UI_BOTTOM_BAR_Y_OFFSET;
        uint32_t total_width = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2;
        uint32_t start_x = (g_ui_ctx.screen_width - total_width) / 2;

        if (release_x >= start_x && release_x <= start_x + UI_BTN_WIDTH &&
            release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
            while (g_ui_ctx.stack_top >= 0) {
                ui_manager_go_back();
            }
            g_ui_ctx.needs_redraw = true;
            return;
        }
        else if (release_x >= start_x + UI_BTN_WIDTH + UI_BTN_SPACING &&
                 release_x <= start_x + UI_BTN_WIDTH * 2 + UI_BTN_SPACING &&
                 release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
            printf("[Touch] REFRESH\n");
            g_ui_ctx.needs_redraw = true;
            return;
        }
        else if (release_x >= start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2 &&
                 release_x <= start_x + UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2 &&
                 release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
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

UIContext* ui_manager_get_context(void)
{
    return &g_ui_ctx;
}

void ui_button_about(void)
{
    printf("=================================\n");
    printf("  Car Terminal v1.0\n");
    printf("  Target: T527 IMX6ULL\n");
    printf("  LCD: 480x272\n");
    printf("  Touch: GT911\n");
    printf("=================================\n");
    fflush(stdout);
}