/**
 * @file screen_rearview.h
 * @brief 后视摄像头界面头文件
 */

#ifndef __SCREEN_REARVIEW_H__
#define __SCREEN_REARVIEW_H__

#include "../core/ui_types.h"

void screen_rearview_draw(UIContext *ctx);
void screen_rearview_handle_touch(UIContext *ctx, int x, int y);
const UIScreenOps* screen_rearview_get_ops(void);

#endif