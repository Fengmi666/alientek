/**
 * @file ui_widgets.h
 * @brief UI通用组件头文件
 *
 * 声明状态栏、按钮、进度条等通用UI组件的绘制函数
 */

#ifndef __UI_WIDGETS_H__
#define __UI_WIDGETS_H__

#include "ui_types.h"

void ui_widgets_init(void);
void ui_widgets_draw_status_bar(void);
void ui_widgets_draw_bottom_bar(void);
void ui_widgets_draw_back_button(void);
void ui_widgets_draw_time_display(void);
void ui_widgets_draw_temp_humidity(float temp, float humidity);
void ui_widgets_draw_button(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                            const char *text, uint32_t text_color);
bool ui_widgets_touch_in_button(int x, int y, uint32_t btn_x, uint32_t btn_y,
                                uint32_t btn_w, uint32_t btn_h);

#endif