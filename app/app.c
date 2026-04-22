/**
 * @file app.c
 * @brief 应用程序核心实现
 *
 * 实现应用程序的生命周期管理：初始化、运行、清理
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include "app.h"
#include "../config/config.h"
#include "../bsp/lcd/lcd.h"
#include "../bsp/touch/touch.h"
#include "ui/core/ui_manager.h"

/**
 * @brief 运行标志
 * 用于控制主循环的退出
 */
static volatile int g_running = 1;

/**
 * @brief 信号处理函数
 * @param signo 信号编号
 *
 * 处理SIGINT和SIGTERM信号，设置退出标志
 */
static void signal_handler(int signo)
{
    if (signo == SIGINT || signo == SIGTERM) {
        g_running = 0;
    }
}

int app_init(AppContext *ctx, const char *font_path)
{
    if (ctx == NULL) {
        return -1;
    }

    memset(ctx, 0, sizeof(AppContext));

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    if (lcd_init() < 0) {
        printf("Failed to initialize LCD\n");
        return -1;
    }

    const char *path = font_path ? font_path : config_get_font_path();
    if (lcd_freetype_init(path, config_get_font_size()) < 0) {
        printf("Warning: Failed to initialize FreeType, Chinese text will not display\n");
    }

    int width, height;
    config_get_screen_size(&width, &height);

    if (touch_init(config_get_touch_device()) < 0) {
        printf("Warning: Failed to initialize touch, continuing anyway\n");
    } else {
        touch_calibrate(width, height);
    }

    if (ui_manager_init() < 0) {
        printf("Failed to initialize UI manager\n");
        return -1;
    }

    ctx->screen_width = width;
    ctx->screen_height = height;
    ctx->initialized = true;

    printf("App initialized: screen=%dx%d\n", width, height);
    return 0;
}

int app_run(AppContext *ctx)
{
    if (ctx == NULL || !ctx->initialized) {
        return -1;
    }

    TouchEvent touch_event;
    int last_x = -1, last_y = -1;

    printf("App running...\n");

    while (g_running) {
        int ret = touch_read_event(&touch_event);
        if (ret > 0) {
            if (touch_event.type == TOUCH_EVENT_PRESS) {
                ui_manager_handle_touch(touch_event.x, touch_event.y, true);
                last_x = touch_event.x;
                last_y = touch_event.y;
            } else if (touch_event.type == TOUCH_EVENT_RELEASE) {
                ui_manager_handle_touch(last_x, last_y, false);
                last_x = -1;
                last_y = -1;
            } else if (touch_event.type == TOUCH_EVENT_MOVE && last_x != -1) {
                ui_manager_handle_touch(touch_event.x, touch_event.y, true);
                last_x = touch_event.x;
                last_y = touch_event.y;
            }
        }

        if (ui_manager_needs_redraw()) {
            ui_manager_redraw();
            lcd_sync();
            ui_manager_set_redraw(false);
        }

        usleep(16000);
    }

    printf("App shutting down...\n");
    return 0;
}

int app_cleanup(AppContext *ctx)
{
    if (ctx == NULL) {
        return -1;
    }

    g_running = 0;

    touch_cleanup();
    lcd_cleanup();

    printf("App cleanup done\n");
    return 0;
}