/**
 * @file screen_settings.h
 * @brief 设置界面头文件
 */

#ifndef __SCREEN_SETTINGS_H__
#define __SCREEN_SETTINGS_H__

#include "../core/ui_types.h"

/**
 * @brief 绘制设置屏幕
 */
void screen_settings_draw(UIContext *ctx);

/**
 * @brief 处理设置屏幕触摸
 */
void screen_settings_handle_touch(UIContext *ctx, int x, int y);

/**
 * @brief 获取设置屏幕操作函数表
 */
const UIScreenOps* screen_settings_get_ops(void);

#endif
