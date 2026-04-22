/**
 * @file screen_nav.h
 * @brief 导航界面头文件
 */

#ifndef __SCREEN_NAV_H__
#define __SCREEN_NAV_H__

#include "../core/ui_types.h"

void screen_nav_draw(UIContext *ctx);
void screen_nav_handle_touch(UIContext *ctx, int x, int y);
const UIScreenOps* screen_nav_get_ops(void);

#endif