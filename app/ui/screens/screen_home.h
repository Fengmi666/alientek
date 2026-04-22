/**
 * @file screen_home.h
 * @brief 首页（主屏幕）头文件
 */

#ifndef __SCREEN_HOME_H__
#define __SCREEN_HOME_H__

#include "../core/ui_types.h"

void screen_home_draw(UIContext *ctx);
void screen_home_handle_touch(UIContext *ctx, int x, int y);
const UIScreenOps* screen_home_get_ops(void);

#endif