/**
 * @file screen_music.h
 * @brief 音乐播放界面头文件
 */

#ifndef __SCREEN_MUSIC_H__
#define __SCREEN_MUSIC_H__

#include "../core/ui_types.h"

/**
 * @brief 绘制音乐屏幕
 */
void screen_music_draw(UIContext *ctx);

/**
 * @brief 处理音乐屏幕触摸
 */
void screen_music_handle_touch(UIContext *ctx, int x, int y);

/**
 * @brief 获取音乐屏幕操作函数表
 */
const UIScreenOps* screen_music_get_ops(void);

#endif
