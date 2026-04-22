/**
 * @file screen_nav.h
 * @brief 导航界面头文件
 */

#ifndef __SCREEN_NAV_H__
#define __SCREEN_NAV_H__

#include "../core/ui_types.h"

/**
 * @brief 绘制导航屏幕
 */
void screen_nav_draw(UIContext *ctx);

/**
 * @brief 处理导航屏幕触摸
 */
void screen_nav_handle_touch(UIContext *ctx, int x, int y);

/**
 * @brief 获取导航屏幕操作函数表
 */
const UIScreenOps* screen_nav_get_ops(void);

#endif
