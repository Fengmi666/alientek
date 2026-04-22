/**
 * @file screen_home.h
 * @brief 首页（主屏幕）头文件
 *
 * 定义主页屏幕的操作接口
 */

#ifndef __SCREEN_HOME_H__
#define __SCREEN_HOME_H__

#include "../core/ui_types.h"

/**
 * @brief 绘制主页
 *
 * @param ctx UI上下文指针
 */
void screen_home_draw(UIContext *ctx);

/**
 * @brief 处理主页触摸
 *
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 */
void screen_home_handle_touch(UIContext *ctx, int x, int y);

/**
 * @brief 获取主页操作函数表
 *
 * @return 主页UIScreenOps指针
 */
const UIScreenOps* screen_home_get_ops(void);

#endif
