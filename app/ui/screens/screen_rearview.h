/**
 * @file screen_rearview.h
 * @brief 后视摄像头界面头文件
 */

#ifndef __SCREEN_REARVIEW_H__
#define __SCREEN_REARVIEW_H__

#include "../core/ui_types.h"

/**
 * @brief 绘制后视屏幕
 */
void screen_rearview_draw(UIContext *ctx);

/**
 * @brief 处理后视屏幕触摸
 */
void screen_rearview_handle_touch(UIContext *ctx, int x, int y);

/**
 * @brief 获取后视屏幕操作函数表
 */
const UIScreenOps* screen_rearview_get_ops(void);

#endif
