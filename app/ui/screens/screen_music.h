/**
 * @file screen_music.h
 * @brief 音乐播放界面头文件
 */

#ifndef __SCREEN_MUSIC_H__
#define __SCREEN_MUSIC_H__

#include "../core/ui_types.h"

void screen_music_draw(UIContext *ctx);
void screen_music_handle_touch(UIContext *ctx, int x, int y);
const UIScreenOps* screen_music_get_ops(void);

#endif