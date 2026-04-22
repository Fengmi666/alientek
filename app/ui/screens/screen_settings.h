/**
 * @file screen_settings.h
 * @brief 设置界面头文件
 */

#ifndef __SCREEN_SETTINGS_H__
#define __SCREEN_SETTINGS_H__

#include "../core/ui_types.h"

void screen_settings_draw(UIContext *ctx);
void screen_settings_handle_touch(UIContext *ctx, int x, int y);
const UIScreenOps* screen_settings_get_ops(void);

#endif