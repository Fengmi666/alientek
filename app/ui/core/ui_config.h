/**
 * @file ui_config.h
 * @brief UI系统配置头文件
 *
 * 定义UI系统的颜色、尺寸、样式等配置宏
 */

#ifndef __UI_CONFIG_H__
#define __UI_CONFIG_H__

#include <stdint.h>

#define UI_COLOR_BG              0x00223344
#define UI_COLOR_STATUS_BAR      0x00111111
#define UI_COLOR_BOTTOM_BAR      0x00222222
#define UI_COLOR_PRIMARY         0x0000A0FF
#define UI_COLOR_TEXT            0x00FFFFFF
#define UI_COLOR_TEXT_DIM        0x00AAAAAA
#define UI_COLOR_BUTTON          0x00334455

#define UI_STATUS_BAR_HEIGHT     25
#define UI_STATUS_BAR_Y          0

#define UI_BACK_BTN_X            5
#define UI_BACK_BTN_Y            30
#define UI_BACK_BTN_W            65
#define UI_BACK_BTN_H            30

#define UI_BOTTOM_BAR_HEIGHT      35
#define UI_BOTTOM_BAR_Y_OFFSET   45

#define UI_BTN_WIDTH             80
#define UI_BTN_HEIGHT            35
#define UI_BTN_SPACING           15

#define UI_HOME_BTN_AREA_Y       100
#define UI_HOME_BTN_WIDTH        90
#define UI_HOME_BTN_HEIGHT       70
#define UI_HOME_BTN_SPACING      20

#define UI_TEMP_HUMIDITY_Y       50

#define UI_SCREEN_STACK_SIZE     4

#define UI_ANIMATION_FPS        60

#define HOME_BTN_OFFSET_X        50
#define HOME_TITLE_OFFSET_Y      80
#define HOME_BTN_TEXT_OFFSET_X   15
#define HOME_BTN_TEXT_OFFSET_Y   25

#endif